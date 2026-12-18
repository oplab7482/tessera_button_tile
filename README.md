# HA Button Tile

A tile for a Home Assistant `button` entity. It shows the entity's icon and name, runs `button.press` when tapped, and can colour its card according to up to four exact name matches.

## Set up

1. Add **HA Button Tile** to a screen in Tessera and build the screen.
2. In Layout, add the **Button** tile and choose a Home Assistant button entity.
3. Optionally choose a pastel background in the tile inspector's Style section. It is the base colour when no name rule matches.
4. Optionally enter up to four exact entity names and choose a colour for each. Turn on **Invert match** to apply a rule when the entity name differs from its text. A blank name disables that rule; the first rule whose condition matches overrides the base.

## Good to know

- The tile follows Home Assistant's entity name and icon when they change. It does not use the entity state.
- Name matching is exact and case-sensitive. An inverted rule matches every non-empty entity name except the one entered, so rule order matters: the first rule whose condition matches wins.
- The icon is read from the entity's `icon` attribute. The tile recognizes Tessera's curated icon set, including
  `mdi:lightbulb-off` and `mdi:light-recessed`; unknown names use the generic button icon.
- Tapping the tile calls Home Assistant's `button.press` action for the selected entity.
