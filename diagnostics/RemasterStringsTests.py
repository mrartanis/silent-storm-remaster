"""Check data/remaster-strings.tsv against the engine sources that use it."""

from pathlib import Path
import re
import unittest

ROOT = Path(__file__).resolve().parents[1]
TABLE = ROOT / 'data' / 'remaster-strings.tsv'
FIRST_ID, LAST_ID = 1900000000, 1999999999


def table_rows():
    lines = TABLE.read_text(encoding='utf-8').splitlines()
    assert lines[0].split('\t') == ['id', 'key', 'en', 'ru'], lines[0]
    return [line.split('\t') for line in lines[1:] if line]


def used_keys():
    keys = set()
    for folder in ('Main', 'Game', 'DBFormat'):
        for path in (ROOT / folder).rglob('*'):
            if path.suffix in ('.cpp', '.h', '.inl'):
                text = path.read_text(encoding='utf-8', errors='replace')
                keys.update(re.findall(r'RemasterString\(\s*"([^"]+)"\s*\)', text))
                # Keyboard reference rows and convenience toggles pass keys to a helper.
                keys.update(re.findall(r'\{"\w+","(keys\.[^"]+)"\}', text))
                keys.update(re.findall(r'toggle\("\w+",\d+,"\w+","([^"]+)"\)', text))
    return keys


class RemasterStringsTests(unittest.TestCase):
    def test_rows_are_complete_and_unique(self):
        rows = table_rows()
        self.assertTrue(rows)
        ids, keys = set(), set()
        for row in rows:
            self.assertEqual(len(row), 4, row)
            number, key, english, russian = row
            self.assertTrue(FIRST_ID <= int(number) <= LAST_ID, row)
            self.assertRegex(key, r'^[a-z0-9]+(\.[A-Za-z0-9_]+)+$')
            self.assertTrue(english.strip() and russian.strip(), row)
            self.assertNotIn(number, ids)
            self.assertNotIn(key, keys)
            ids.add(number)
            keys.add(key)

    def test_sources_use_exactly_the_table_keys(self):
        table = {row[1] for row in table_rows()}
        used = used_keys()
        self.assertEqual(sorted(used - table), [], 'keys used in code but missing from the table')
        self.assertEqual(sorted(table - used), [], 'table keys no longer used in code')


if __name__ == '__main__':
    unittest.main()
