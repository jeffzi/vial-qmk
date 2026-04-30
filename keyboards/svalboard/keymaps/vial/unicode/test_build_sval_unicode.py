from __future__ import annotations

import importlib.util
import json
from pathlib import Path
from types import ModuleType

import pytest


SCRIPT = Path(__file__).with_name("build_sval_unicode.py")


@pytest.fixture
def builder() -> ModuleType:
    spec = importlib.util.spec_from_file_location("build_sval_unicode", SCRIPT)
    assert spec is not None
    module = importlib.util.module_from_spec(spec)
    assert spec.loader is not None
    spec.loader.exec_module(module)
    return module


def write_tsv(path: Path, rows: list[tuple[str, str]]) -> None:
    lines = ["id\tshort_name\ttitle\tlower\tupper\tlanguages"]
    for index, (id_, languages) in enumerate(rows, start=0xE0):
        lines.append(
            f"{id_}\t{id_}\\n{id_.lower()}\t{id_} title\t{index:04X}\t{index - 0x20:04X}\t{languages}"
        )
    path.write_text("\n".join(lines) + "\n", encoding="utf-8")


def write_base_json(path: Path) -> None:
    path.write_text(
        json.dumps(
            {
                "name": "Svalboard Vial Definition",
                "customKeycodes": [
                    {"name": "SV_LEFT_DPI_INC", "shortName": "Left", "title": "Left"},
                    {"name": "SV_TURBO_SCAN", "shortName": "Turbo", "title": "Turbo"},
                ],
            }
        )
        + "\n",
        encoding="utf-8",
    )


def _common_args(tmp_path: Path, *, languages: str, out_json: Path | None = None) -> list[str]:
    args = [
        "--tsv", str(tmp_path / "unicode_accents.tsv"),
        "--base", str(tmp_path / "vial.json"),
        "--languages", languages,
        "--out-keycodes-h", str(tmp_path / "sval_unicode_keycodes.h"),
        "--out-h", str(tmp_path / "sval_unicode_generated.h"),
        "--out-c", str(tmp_path / "sval_unicode_generated.c"),
    ]
    if out_json is not None:
        args += ["--out-json", str(out_json)]
    return args


def test_main_when_json_output_omitted_does_not_write_vial_json(
    tmp_path: Path, builder: ModuleType
) -> None:
    write_tsv(tmp_path / "unicode_accents.tsv", [("E_ACUTE", "french")])
    write_base_json(tmp_path / "vial.json")

    result = builder.main(_common_args(tmp_path, languages="french"))

    assert result == 0
    assert (tmp_path / "sval_unicode_keycodes.h").exists()
    assert (tmp_path / "sval_unicode_generated.h").exists()
    assert (tmp_path / "sval_unicode_generated.c").exists()
    assert "SV_E_ACUTE = SV_UNICODE_ACCENT_FIRST" in (
        tmp_path / "sval_unicode_keycodes.h"
    ).read_text(encoding="utf-8")
    assert (
        json.loads((tmp_path / "vial.json").read_text(encoding="utf-8"))["customKeycodes"][-1]["name"]
        == "SV_TURBO_SCAN"
    )
    assert not (tmp_path / "generated_vial.json").exists()


def test_main_when_json_output_given_appends_accent_keycodes_in_order(
    tmp_path: Path, builder: ModuleType
) -> None:
    write_tsv(tmp_path / "unicode_accents.tsv", [("E_ACUTE", "french"), ("N_TILDE", "spanish")])
    write_base_json(tmp_path / "vial.json")
    out_json = tmp_path / "generated_vial.json"

    result = builder.main(_common_args(tmp_path, languages="french", out_json=out_json))

    assert result == 0
    names = [
        entry["name"]
        for entry in json.loads(out_json.read_text(encoding="utf-8"))["customKeycodes"]
    ]
    assert names == ["SV_LEFT_DPI_INC", "SV_TURBO_SCAN", "SV_E_ACUTE"]


def test_main_when_language_selected_filters_keycodes_to_active_language(
    tmp_path: Path, builder: ModuleType
) -> None:
    write_tsv(tmp_path / "unicode_accents.tsv", [("E_ACUTE", "french"), ("N_TILDE", "spanish")])
    write_base_json(tmp_path / "vial.json")

    result = builder.main(_common_args(tmp_path, languages="french"))

    assert result == 0
    keycodes = (tmp_path / "sval_unicode_keycodes.h").read_text(encoding="utf-8")
    assert "SV_E_ACUTE = SV_UNICODE_ACCENT_FIRST" in keycodes
    assert "SV_N_TILDE" not in keycodes


def test_main_when_language_is_unknown_exits_with_known_languages(
    tmp_path: Path, builder: ModuleType
) -> None:
    write_tsv(tmp_path / "unicode_accents.tsv", [("E_ACUTE", "french")])
    write_base_json(tmp_path / "vial.json")

    with pytest.raises(SystemExit, match="Unknown UNICODE_LANGUAGES"):
        builder.main(_common_args(tmp_path, languages="klingon"))


@pytest.mark.parametrize(
    "accent_count,exceeds_budget",
    [
        pytest.param(44, False, id="at_limit"),
        pytest.param(45, True, id="over_limit"),
    ],
)
def test_main_when_language_keycode_budget_boundary(
    tmp_path: Path, builder: ModuleType, accent_count: int, exceeds_budget: bool
) -> None:
    write_tsv(tmp_path / "unicode_accents.tsv", [(f"ACCENT_{i}", "large") for i in range(accent_count)])
    write_base_json(tmp_path / "vial.json")

    if exceeds_budget:
        with pytest.raises(SystemExit, match=r"Too many SV_\* keycodes"):
            builder.main(_common_args(tmp_path, languages="large"))
    else:
        assert builder.main(_common_args(tmp_path, languages="large")) == 0
