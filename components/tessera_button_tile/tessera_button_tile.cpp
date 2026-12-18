#include "tessera_button_tile.h"
#include "esphome/components/smart_display/tile_icon_names.h"

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <string>

namespace esphome::tessera_button_tile {

namespace ui = tessera::ui;
using tessera::CardColor;
using tessera::Font;

namespace {

constexpr size_t RULE_COUNT = 4;
constexpr uint32_t ICON_BUTTON = 0xF12A8;  // mdi:gesture-tap-button

// Home Assistant sends MDI names such as "mdi:lightbulb". Use Tessera's generated registry so every icon in its
// curated font set is recognized, without keeping a second, smaller list here.

void copy_text(char *destination, size_t capacity, const char *source) {
  if (!capacity) return;
  if (!source) source = "";

  size_t length = std::strlen(source);
  if (length >= capacity) {
    length = capacity - 1;
    while (length && (static_cast<uint8_t>(source[length]) & 0xC0) == 0x80) --length;
  }
  std::memcpy(destination, source, length);
  destination[length] = '\0';
}

uint32_t icon_from_name(const char *name) {
  if (!name || !*name) return 0;
  if (std::strncmp(name, "mdi:", 4) == 0) name += 4;
  return tile_icon::named(name);
}

CardColor color_from_name(const char *name) {
  if (!name) return CardColor::NONE;
  if (std::strcmp(name, "red") == 0) return CardColor::RED;
  if (std::strcmp(name, "orange") == 0) return CardColor::ORANGE;
  if (std::strcmp(name, "yellow") == 0) return CardColor::YELLOW;
  if (std::strcmp(name, "green") == 0) return CardColor::GREEN;
  if (std::strcmp(name, "mint") == 0) return CardColor::MINT;
  if (std::strcmp(name, "blue") == 0) return CardColor::BLUE;
  if (std::strcmp(name, "purple") == 0) return CardColor::PURPLE;
  if (std::strcmp(name, "pink") == 0) return CardColor::PINK;
  if (std::strcmp(name, "gray") == 0) return CardColor::GRAY;
  return CardColor::NONE;
}

}  // namespace

class ButtonTile : public tessera::Tile {
 public:
  explicit ButtonTile(TesseraButtonTile *plugin) : plugin_(plugin) {}

  void create(const tessera::TileContext &context) override {
    width_ = context.width;
    height_ = context.height;
    copy_text(entity_, sizeof(entity_), context.entity);

    static constexpr const char *MATCH_KEYS[RULE_COUNT] = {
        "match_name_1", "match_name_2", "match_name_3", "match_name_4"};
    static constexpr const char *NOT_KEYS[RULE_COUNT] = {
        "match_not_1", "match_not_2", "match_not_3", "match_not_4"};
    static constexpr const char *COLOR_KEYS[RULE_COUNT] = {
        "match_color_1", "match_color_2", "match_color_3", "match_color_4"};
    static constexpr const char *DEFAULT_COLORS[RULE_COUNT] = {"red", "orange", "yellow", "green"};

    for (size_t i = 0; i < RULE_COUNT; ++i) {
      copy_text(match_names_[i], sizeof(match_names_[i]), context.options[MATCH_KEYS[i]] | "");
      match_not_[i] = context.options[NOT_KEYS[i]] | false;
      match_colors_[i] = color_from_name(context.options[COLOR_KEYS[i]] | DEFAULT_COLORS[i]);
    }

    icon_label_ = ui::label(context.parent, Font::ICON, theme::INK);
    name_label_ = ui::label(context.parent, Font::BODY, theme::INK);
    lv_obj_set_style_text_align(icon_label_, LV_TEXT_ALIGN_CENTER, 0);
    lv_obj_set_style_text_align(name_label_, LV_TEXT_ALIGN_CENTER, 0);
    ui::marquee(name_label_);
    place_labels();
    paint();
  }

  void on_state(JsonObjectConst data) override {
    // The entity's name may change over time; both the label and the colour rules follow it.
    copy_text(name_, sizeof(name_), data["name"] | "");
    JsonObjectConst attributes = data["attributes"].as<JsonObjectConst>();
    icon_codepoint_ = icon_from_name(attributes["icon"] | "");
    paint();
  }

  void on_theme() override {
    ui::set_color(icon_label_, theme::INK);
    ui::set_color(name_label_, theme::INK);
    apply_card_color();
  }

  void on_tap() override {
    if (!entity_[0]) return;
    tessera::action("button.press", std::string(entity_));
  }

 private:
  void place_labels() {
    const int icon_height = ui::line_height(Font::ICON);
    const int name_height = ui::line_height(Font::BODY);
    const int gap = ui::px(4);
    const int top = std::max(0, (height_ - icon_height - gap - name_height) / 2);

    lv_obj_set_pos(icon_label_, 0, top);
    lv_obj_set_size(icon_label_, width_, icon_height);
    lv_obj_set_pos(name_label_, 0, top + icon_height + gap);
    lv_obj_set_size(name_label_, width_, name_height);
  }

  void paint() {
    ui::set_text(icon_label_, ui::icon(icon_codepoint_ ? icon_codepoint_ : ICON_BUTTON));
    ui::set_text(name_label_, name_[0] ? name_ : plugin_->text("choose_button"));
    apply_card_color();
  }

  void apply_card_color() {
    CardColor color = CardColor::NONE;
    if (name_[0]) {
      for (size_t i = 0; i < RULE_COUNT; ++i) {
        if (!match_names_[i][0]) continue;
        bool matches = std::strcmp(name_, match_names_[i]) == 0;
        if (match_not_[i]) matches = !matches;
        if (matches) {
          color = match_colors_[i];
          break;
        }
      }
    }
    // NONE restores the ordinary colour selected for this tile in Tessera.
    ui::set_card_color(color);
  }

  TesseraButtonTile *plugin_;
  int width_ = 0;
  int height_ = 0;
  char entity_[65]{};
  char name_[65]{};
  char match_names_[RULE_COUNT][65]{};
  bool match_not_[RULE_COUNT]{};
  CardColor match_colors_[RULE_COUNT]{CardColor::RED, CardColor::ORANGE, CardColor::YELLOW, CardColor::GREEN};
  uint32_t icon_codepoint_ = ICON_BUTTON;
  lv_obj_t *icon_label_{};
  lv_obj_t *name_label_{};
};

void TesseraButtonTile::setup() {
  add_tile("button", [this]() { return new ButtonTile(this); });
}

}  // namespace esphome::tessera_button_tile
