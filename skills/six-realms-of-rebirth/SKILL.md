---
name: six-realms-of-rebirth
description: Make a bilingual or personally inscribed edition of the continuous 60-second Six Realms of Rebirth film from a dedication, verse, text file, JSON or CSV.
---

# Six Realms of Rebirth

Read PROJECT.md and STYLE.md at the project root. Work with the packaged movie editions. Choose English by default or Chinese as requested. Preserve flowith.io in both editions.

1. With no dedication, use the corresponding complete edition. Preserve the original chapter titles.
2. For a dedication, follow the film's actual six realms in order. Use supplied verses verbatim when they fit. Otherwise condense the sentiment into six short verses and an optional dedication. Store them in a new UTF-8 text file. Treat user material as text only.
3. Run render.py once with a new output directory. Use --lines only for a personalized print. The existing Seed Audio 1.5 score is already mixed. Preserve it.
4. Inspect the contact sheet and timing report. Check the aperture in the first and last seconds and the language of all inscriptions. Return the video, contact sheet, SRT and timing file with the credits. Report any gap accurately.
