"""Regenerate the embedded C++ dictionary after editing locales/en.json."""
import json
from pathlib import Path

root = Path(__file__).resolve().parents[1]
translations = json.loads((root / "locales/en.json").read_text(encoding="utf-8"))
header = (
    "#pragma once\n"
    "struct Translation { const char* polish; const char* english; };\n"
    "inline constexpr Translation englishTranslations[]={\n"
    + "".join(
        "{" + json.dumps(source, ensure_ascii=False) + ","
        + json.dumps(target, ensure_ascii=False) + "},\n"
        for source, target in translations.items()
    )
    + "};\n"
)
(root / "locales/en.generated.h").write_text(header, encoding="utf-8")
print(f"Generated {len(translations)} embedded translations")

aliases_path = root / "locales/spelling-aliases.json"
if aliases_path.exists():
    aliases = json.loads(aliases_path.read_text(encoding="utf-8"))
    header = (
        "#pragma once\n"
        "struct SpellingAlias { const char* corrected; const char* original; };\n"
        "inline constexpr SpellingAlias spellingAliases[]={\n"
        + "".join(
            "{" + json.dumps(source, ensure_ascii=False) + ","
            + json.dumps(original, ensure_ascii=False) + "},\n"
            for source, original in aliases.items()
        )
        + "};\n"
    )
    (root / "locales/spelling-aliases.generated.h").write_text(header, encoding="utf-8")
    print(f"Generated {len(aliases)} reading-history spelling aliases")
