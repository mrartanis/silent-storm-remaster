# Interface strings

[Русский](strings.md) · [Back to tasks](README.en.md)

- Original game text comes from `game.db` and stays unchanged. Text added by the engine lives in [data/remaster-strings.tsv](../data/remaster-strings.tsv): tab-separated `id`, `key`, English and Russian text. The build embeds the table in the engine.
- In code, use `NDb::RemasterString("key")` from [RemasterStrings.h](../DBFormat/RemasterStrings.h). Do not add string pairs or language checks to code.
- Give a new string the next free `id` in 1900000000–1999999999 and a `section.name` key. Fill in both languages. Keep markup shared by both languages in code.
- The language follows the loaded data: a Russian edition gets Russian text, anything else gets English. A `game.db` string with the same `id`, for example from a mod, replaces the table text.
- `RemasterStringsTests` checks the table against the keys used in code; `RemasterStringTable` checks embedding and language selection on game data.
