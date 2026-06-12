# CatCatCard Asset Manifest

## Runtime Asset Root

All runtime assets are organized under `assets/`.

## Cards

Path: `assets/images/cards/`

- `back.png`: card back.
- `{color}_{value}.png`: card face, where `color` is `red`, `green`, `purple`, or `brown`, and `value` is `1` to `6`.
- Current count: 25 files, including 24 card faces and 1 back.
- Runtime usage: player hand card faces, AI hand backs, and center deck pile all use these textures when available.
- Normal mode and function mode both reserve the 3x3 center slot for the active deck visual. Normal mode draws the normal card back there; function mode draws the function card back there.

## Function Cards

Path: `assets/images/function_cards/`

- `back.jpg`: function card back.
- `excite.jpg`: source `兴奋喵.jpg`.
- `freeze.jpg`: source `冰冻喵.jpg`.
- `fortune.jpg`: source `发财喵.jpg`.
- `shrink.jpg`: source `变小喵.jpg`.
- `recolor.jpg`: source `变色喵.jpg`.
- `veto.jpg`: source `否决喵.jpg`.
- `demolish.jpg`: source `拆迁喵.jpg`.
- `bankrupt.jpg`: source `破产喵.jpg`.
- `greed.jpg`: source `贪心喵.jpg`.
- `skip.jpg`: source `跳过喵.jpg`.
- `sabotage.jpg`: source `过河拆喵.jpg`.
- `steal.jpg`: source `顺手牵喵.jpg`.
- Current count: 13 files, including 12 function card faces and 1 function card back.
- Runtime status: card faces/back are wired into the function deck, player hand cards, AI hand backs, and the 3x3 center deck slot. Function cards intentionally use the same display size as normal cards; the mode difference comes from the card face/back artwork. Player can click the center function-card deck to draw one function card and end the function-card turn; AI currently draws automatically as a placeholder action. Effect logic is implemented for skip, demolish, veto, and freeze; remaining effects are pending. Effect *presentation* assets (markers, animations, SFX) are mostly missing — see `FUNCTION_CARD_EFFECTS.md`.

## Cats

Path: `assets/images/cats/`

- `{color}.png`: standalone cat art for `red`, `green`, `purple`, and `brown`.
- Current count: 4 files.

## Placements

Path: `assets/images/placements/`

- `{cup_color}_{cat_color}.png`: combined cup + placed cat art.
- `cup_color` and `cat_color` currently use `red`, `green`, `blue`, `brown`, and `white`.
- Current count: 20 files.
- Runtime usage: occupied non-white cup cells use these combined images when available.
- White cup note: there are no `white_{cat_color}.png` cup-base placement files, so the runtime uses `cup_white.png` plus a standalone cat image instead of querying missing files.
- Code mapping: gameplay `Pink -> red`; gameplay `Purple -> purple` for card faces, but `Purple -> blue` for placement art because the placement source files use `blue`.

## Cups And Tiles

Path: `assets/images/cups/`

- `cup_red.png`, `cup_green.png`, `cup_purple.png`, `cup_brown.png`, `cup_white.png`.
- `tile_red.png`, `tile_blue.png`, `tile_white.png`.

## Backgrounds

Path: `assets/images/backgrounds/`

- `room.jpg`: default room background.
- `rain.jpg`, `night.jpg`, `sunset.jpg`, `christmas.jpg`: optional room themes.
- Runtime usage: shop background selection writes the selected theme into the current game session; the playing scene renders that selected texture.
- Source-image note: current room background files contain top/bottom black bars. Runtime rendering crops these bars in `RenderSystem::DrawBackground()` before scaling to the window; source files are preserved unchanged.

## Characters

Path: `assets/images/characters/`

- `opponent.png`: AI-side character.
- `player.png`: player-side character.
- `kitty.png`, `mermaid.png`, `cinderella.png`, `elsa.png`, `hero.png`, `belle.png`, `wild.png`: optional character skins.
- Runtime usage: shop character selection writes the selected player character into the current game session; `opponent.png` remains fixed for AI.

## UI

Path: `assets/images/ui/main/`

- `menu_background.jpg`: main/menu background candidate.

Path: `assets/images/ui/home/`

- `background.jpg`: extracted from `首页.svg` image 0, used as the home screen background.
- `title.png`: extracted title art.
- `button_start.png`: start-game button.
- `button_normal_mode.png`: normal card mode entry, extracted from `首页.svg`.
- `button_function_mode.png`: function card mode entry, extracted from `首页.svg`.
- `panel_mode.png`: large decorative panel, extracted from `首页.svg`; reserved for mode/rules overlays.
- `button_shop.png`: shop button placeholder.
- `button_settings.png`: settings button placeholder.
- `button_music.png`: music button placeholder.
- `button_rules.png`: rules button placeholder.
- `svg_image_*.png/jpg`: raw extracted pieces from `素材/首页.svg`, kept for traceability.
- Source-image note: `background.jpg` also contains top/bottom black bars; runtime rendering crops them in `RenderSystem::DrawBackground()` before drawing the home screen.

Path: `assets/images/ui/shop/`

- `background.jpg`: shop background.
- `coin.png`, `coin_pool.png`.
- `exit.png`.
- `arrow_left.png`, `arrow_right.png`.
- `panel_left.png`, `panel_right.png`.
- `text_character_skin.png`, `text_background_skin.png`.
- Runtime usage: first shop pass uses background, arrow, and exit textures for preview/selection only; buying, locking, and currency are not implemented yet.
- Source-image note: `background.jpg` contains top/bottom black bars. Runtime rendering crops them in `RenderSystem::DrawBackground()`. Background skin previews also crop the source room theme images before fitting into the preview panel.
- UI note: `panel_left.png` / `panel_right.png` and `text_character_skin.png` / `text_background_skin.png` are preserved in assets, but runtime currently draws clean programmatic panels and font titles to avoid opaque black blocks baked into these source images.

## Source Policy

The original Chinese-named source folders under `素材/` are preserved. Runtime code should use only stable English paths under `assets/`.

## Pending Effect Assets (not yet created)

Function card *effect presentation* needs assets that do not exist yet; effects currently fall back to programmer-drawn primitives or text. Proposed paths (confirm/adjust when wired in):

- `assets/images/effects/marker_{effect}.png`: persistent status markers (e.g. `marker_freeze.png` to replace the temporary ice-blue outline + "冻" glyph on frozen cups).
- `assets/images/effects/anim_{effect}/`: trigger animation frames/spritesheets (e.g. `anim_demolish/`, `anim_recolor/`).
- `assets/images/ui/recolor_palette.png`: color-picker panel for the Recolor card's second-step target selection.
- `assets/audio/sfx/{effect}.ogg`: per-effect sound (e.g. `skip.ogg`, `freeze.ogg`).

See `FUNCTION_CARD_EFFECTS.md` for per-card effect semantics, implementation status, and the full asset-need summary.
