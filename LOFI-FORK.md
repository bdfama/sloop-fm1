# SLOOP lofi-fork (bdfama/sloop-fm1, branch `lofi`)

Bovenop SLOOP 2.8.4. Alles wat hieronder staat is nieuw; de rest werkt zoals in [GUIDE.md](GUIDE.md).
De bestaande klank is bit-voor-bit gelijk (de 182 golden renders van SLOOP zijn ongewijzigd).

## Nieuwe INSERT-types (FX → INSERT, per track, ook op de drumtrack)

| Type | A | B | C | Wat |
|---|---|---|---|---|
| **TAPE** | WOW | FLUT | AGE | Bandje: trage toonhoogte-zweving (tot ±0,8 %), snelle flutter (tot ±1 %), AGE = verzadiging + hoge tonen eraf |
| **OCTFZ** | DRIVE | TONE | LEVEL | Octaaf-fuzz: gelijkgericht, klinkt een octaaf hoger |
| **GATE** | DRIVE | TONE | LEVEL | "Starved" fuzz: sputtert en valt weg op zachte uitklinkers |
| **MUFF** | DRIVE | TONE | LEVEL | Twee soft-clips achter elkaar: dik, lange sustain |

Met INSERT 2 → MIX meng je droog en nat. TAPE op 50 % MIX klinkt als een zachte chorus.

## GLO → LO-FI: een lo-fi scène in één draai

**SCENE**: DUSTY · VINYL · TAPE · RADIO · RAINY · CHILL · CLEAN. **AMT**: hoe sterk (96 = standaard).
Een scène zet DUST, de TEXTURE-laag (vinyl, tape, regen, radio, ruimte), de reverb, en een INSERT
(TAPE op de synths, CRUSH/SOFT op de drums) op tracks waarvan de INSERT **uit** stond. Een INSERT die je
zelf gekozen hebt blijft staan. Swing wordt alleen gezet als die op 0 stond. **CLEAN** haalt DUST, de laag
en de INSERTs die de kiezer zette weer weg. Knop 3 en 4 op die pagina: DUST en het niveau van de laag.

## GLO → PARTS en de song-parts (intro, couplet, refrein, bridge, outro)

Houd **GLO** vast; toetsen **11–15** zijn **INTRO · VERSE · CHORUS · BRIDGE · OUTRO**: vijf opgeslagen
mute-standen (track-mutes én de drum-geluid-mutes van EDIT + zwarte toets).

- Tik op een **lege** part: de huidige mutes worden erin bewaard (*INTRO SAVED*).
- Tik op een **andere** part: die mutes komen terug, op de volgende maat (PART Q).
- Tik nog eens op de part die speelt: opnieuw bewaren met wat je net hebt veranderd.
- De parts horen bij de song (niet bij sectie A–D) en blijven bewaard na uitzetten.

Instellingen op **GLO → PARTS**:

| Knop | Opties | |
|---|---|---|
| MUTE Q | NOW · BEAT · BAR | wanneer GLO + toets 1–4 (mute) ingaat; NOW = zoals altijd |
| PART Q | NOW · BEAT · BAR | wanneer een part ingaat (standaard BAR) |
| FADE | FAST · BEAT · BAR · 2 BAR · 4 BAR | hoe lang een mute in- of uitfadet: lange fades voor intro's en outro's |

## Bouwen

GitHub Actions (`.github/workflows/build.yml`) bouwt bij elke push `felucca.fwsc` en draait alle hosttests.
Download het via Actions → de run → Artifacts. Installeren: zoals in [README.md](README.md#install) (maak eerst een backup).
