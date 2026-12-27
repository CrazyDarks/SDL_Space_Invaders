# Space Invaders (SDL2)

Jednoduchá hra **Space Invaders** naprogramovaná v jazyce C s využitím knihoven **SDL2**, **SDL2_image** a **SDL2_ttf**.

## Popis hry

Hráč ovládá vesmírnou loď ve spodní části obrazovky a snaží se zničit pohybující se nepřátelskou formaci (křižník složený z bloků pancíře a děl), která se pohybuje do stran, postupně klesá a střílí směrem dolů.

### Hlavní funkce

- **Úvodní menu** s výběrem obtížnosti (`EASY` / `NORMAL` / `HARD` – počet životů, rychlost formace, frekvence střelby nepřátel a cooldown rakety), tlačítky `PLAY` a `EXIT` a zobrazením **Top 5 nejlepších skóre** (ukládaných do souboru `highscores.txt`).
- **Hráčova loď** s plynulým pohybem doleva/doprava a krátkou nezranitelností po zásahu (blikání).
- **Dvě zbraně hráče**:
  - **Laser** (`Space`) s krátkým cooldownem (`0.15 s`).
  - **Raketa** (`E`) s cooldownem (`4 s`), ukazatelem nabití vlevo dole a plošným výbuchem (poškození `3` v okruhu `55 px`).
- **Nepřátelská formace**:
  - Bloky pancíře (`1 HP`, `10` bodů) a děla (`2 HP`, `30` bodů).
  - Náhodná palba z aktivních děl směrem na hráče.
  - Po zničení všech bloků následuje další vlna (vyšší rychlost pohybu a častější střelba).
- **Bunkry (4 ks)**:
  - Chrání hráče před nepřátelskými projektily.
  - Každý blok má `3 HP` a mění barvu podle poškození (zelená → žlutá → červená → rozpad).
- **Animované výbuchy** při zásahu raketou, zničení nepřítele, rozpadu bloku bunkru i zásahu hráče.
- **HUD**: zobrazení aktuálního skóre, čísla vlny, životů (ikonky srdcí) a nabití rakety.
- **Game Over obrazovka** se zobrazením konečného skóre, žebříčku rekordů a možností okamžitého restartu.

## Ovládání

| Akce | Klávesa / Myš |
| --- | --- |
| Pohyb doleva / doprava | `A` / `D` nebo `←` / `→` |
| Výstřel laseru | `Space` |
| Výstřel rakety | `E`|
| Spuštění / restart hry | `Enter`, `Space` nebo kliknutí na `PLAY` |
| Návrat do menu / ukončení | `Esc` nebo kliknutí na `EXIT` |

## Struktura projektu

- `src/main.c` – vstupní bod programu (`main`).
- `src/game.h`, `src/game.c` – hlavní smyčka hry, stavy (`MENU`, `PLAYING`, `GAMEOVER`), kolize, výbuchy, HUD a vykreslování.
- `src/player.h`, `src/player.c` – hráčova loď, pohyb a nezranitelnost po zásahu.
- `src/bullet.h`, `src/bullet.c` – laser, raketa hráče a nepřátelské projektily.
- `src/enemy.h`, `src/enemy.c` – generování, pohyb, rotace bloků, střelba a počítání nepřátel.
- `src/bunker.h`, `src/bunker.c` – generování, stav a vykreslování ochranných bunkrů.
- `src/score.h`, `src/score.c` – načítání, řazení a ukládání nejlepších skóre do `highscores.txt`.
- `Image/` – grafické textury (sprity lodě, zbraní, nepřátel, srdcí a tlačítek).
- `arial.ttf` – font pro vykreslování textů v menu a HUD.
- `Makefile` – automatizace překladu.

## Závislosti

Pro překlad a spuštění jsou potřeba:

- `gcc`
- `make`
- `libsdl2-dev`
- `libsdl2-image-dev`
- `libsdl2-ttf-dev`

Na Ubuntu/Debianu lze nainstalovat příkazem:

```bash
sudo apt install gcc make libsdl2-dev libsdl2-image-dev libsdl2-ttf-dev
```

## Překlad a spuštění

```bash
# Překlad
make

# Spuštění
./space_invaders
```

### Kontrola paměti (AddressSanitizer + UBSan)

```bash
make asan
./space_invaders_asan
```

### Vyčištění vygenerovaných souborů

```bash
make clean
```

## Poznámka k odevzdání (Kelvin)

Do systému Kelvin nahrávejte pouze zdrojové a potřebné soubory: `src/*.c`, `src/*.h`, `Image/`, `arial.ttf`, `Makefile` a `README.md` (bez binárních souborů a `highscores.txt`).
