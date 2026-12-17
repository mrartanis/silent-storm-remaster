#pragma once
#include <string>
#include <vector>
namespace NDb {
// Interface text added by the engine, kept in data/remaster-strings.tsv and built into the binary.
struct SRemasterString { int id; std::string key; std::wstring english, russian; };
const std::vector<SRemasterString>& RemasterStrings();
// True when the loaded game data (base plus mods) is a Russian edition.
bool RussianGameData();
// A game.db string with the entry's id (for example from a mod) wins; otherwise the text follows
// the language of the loaded game data. Unknown keys are returned as is so they stay visible.
std::wstring RemasterString(const char* key);
}
