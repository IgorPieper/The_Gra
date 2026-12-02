"""Apply spelling-only edits to Polish game literals; keep English text intact."""
import json
import re
from pathlib import Path

root = Path(__file__).resolve().parents[1]
corrections = {
    "Zakoczenie": "Zakończenie",
    "krwii": "krwi",
    "zdąrzyłeś": "zdążyłeś",
    "zdąrzyli": "zdążyli",
    "labolatorium": "laboratorium",
    "drzwii": "drzwi",
    "pierszy": "pierwszy",
    "zwięczeniem": "zwieńczeniem",
    "wytrzewione": "wytrzebione",
    "na codzień": "na co dzień",
    "maraźmie": "marazmie",
    "jaskrawo zielona": "jaskrawozielona",
    "Polanna": "Polana",
    "rzekłą": "rzekła",
    "Nie idealny": "Nieidealny",
    "przecieły": "przecięły",
    "nadąrzyć": "nadążyć",
    "Ztrudzone": "Strudzone",
    "przeskadzać": "przeszkadzać",
    "zorientowałęś": "zorientowałeś",
    "Nie głęboka": "Niegłęboka",
    "ludzią": "ludziom",
    "Anty bohater": "Antybohater",
    "pojawiłą": "pojawiła",
    "Ściągneliśmy": "Ściągnęliśmy",
    "nie równym": "nierównym",
    "Za prawdę": "Zaprawdę",
    "bezlaktozy": "bez laktozy",
    "bandarzy": "bandaży",
    "w około": "wokoło",
    "tej anomali ": "tej anomalii ",
    "dowidzenia": "do widzenia",
    "zwarzając": "zważając",
    "na siłe": "na siłę",
    "jakgdyby": "jak gdyby",
    "chumrki": "chmurki",
    "zaczeły": "zaczęły",
    "ukratkiem": "ukradkiem",
    "otaricie": "otarcie",
    "sprzedarzy": "sprzedaży",
    "mrzawka": "mżawka",
    "Debugujaca": "Debugująca",
    "Niesmiertelnosc": "Nieśmiertelność",
    "Wysokosc": "Wysokość",
    "Szerokosc": "Szerokość",
}


def corrected(text):
    for before, after in corrections.items():
        text = text.replace(before, after)
    return text


def history_trim(text):
    text = text.rstrip(" \r\n")
    return text.rstrip("\xa0")


aliases_path = root / "locales/spelling-aliases.json"
aliases = json.loads(aliases_path.read_text(encoding="utf-8")) if aliases_path.exists() else {}
changed = []
literal = re.compile(r'"([^"\n]*)"')
for path in root.glob("*.cpp"):
    source = path.read_text(encoding="utf-8")

    def replace(match):
        before = match[1]
        after = corrected(before)
        if after != before:
            changed.append((path.name, before.rstrip(), after.rstrip()))
            canonical = history_trim(before)
            key = history_trim(after)
            assert key not in aliases or aliases[key] == canonical
            aliases[key] = canonical
        return '"' + after + '"'

    updated = literal.sub(replace, source)
    if source != updated:
        path.write_text(updated, encoding="utf-8", newline="")

path = root / "locales/en.json"
translations = json.loads(path.read_text(encoding="utf-8"))
updated = {}
for source, english in translations.items():
    key = corrected(source)
    assert key not in updated or updated[key] == english
    updated[key] = english
path.write_text(json.dumps(updated, ensure_ascii=False, indent=2) + "\n", encoding="utf-8")
aliases_path.write_text(json.dumps(aliases, ensure_ascii=False, indent=2) + "\n", encoding="utf-8")
(root / ".tools/spelling-changes.json").write_text(json.dumps(changed, ensure_ascii=False, indent=2), encoding="utf-8")
print(f"Corrected {len(changed)} Polish literals; retained {len(aliases)} reading-history aliases")
