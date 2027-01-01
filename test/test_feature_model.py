"""Checks of the feature model in KConfig and of the features that the variants select."""

from pathlib import Path

import pytest
import spl_core
from spl_core.kconfig.kconfig import KConfig, TriState

pytestmark = [
    pytest.mark.gate_develop_pr,
    pytest.mark.gate_develop_push,
    pytest.mark.gate_develop_nightly,
    pytest.mark.gate_release_pr,
    pytest.mark.gate_release,
]

REPO_ROOT = Path(__file__).parent.parent


@pytest.fixture(autouse=True)
def spl_core_dir(monkeypatch):
    # KConfig sources the spl-core feature model through $(SPL_CORE_DIR), like the CMake build sets it.
    monkeypatch.setenv("SPL_CORE_DIR", str(Path(spl_core.__file__).parent))


def features(config_file: Path) -> dict:
    """Return the feature values that the build generates from a configuration, keyed by symbol name."""
    config = KConfig(REPO_ROOT / "KConfig", config_file).config
    return {element.name: element.value for element in config.elements}


def auto_off_config(tmp_path: Path, lines: str) -> Path:
    config_file = tmp_path / "config.txt"
    config_file.write_text(lines, encoding="utf-8")
    return config_file


@pytest.mark.parametrize("variant", ["Sleep", "IDEA/Sloemada"])
def test_variant_switches_off_after_10_seconds(variant):
    # Arrange
    config_file = REPO_ROOT / "variants" / variant / "config.txt"

    # Act
    values = features(config_file)

    # Assert
    assert values.get("AUTO_OFF") == TriState.Y
    assert values.get("AUTO_OFF_TIMEOUT") == 10


@pytest.mark.parametrize("variant", ["Disco", "Spa"])
def test_variant_does_not_switch_off_by_itself(variant):
    # Arrange
    config_file = REPO_ROOT / "variants" / variant / "config.txt"

    # Act
    values = features(config_file)

    # Assert
    assert values.get("AUTO_OFF", TriState.N) == TriState.N
    assert "AUTO_OFF_TIMEOUT" not in values


@pytest.mark.parametrize("timeout", [5, 7200])
def test_timeout_accepts_the_limits_of_its_range(tmp_path, timeout):
    # Arrange
    config_file = auto_off_config(tmp_path, f"CONFIG_AUTO_OFF=y\nCONFIG_AUTO_OFF_TIMEOUT={timeout}\n")

    # Act
    values = features(config_file)

    # Assert
    assert values["AUTO_OFF_TIMEOUT"] == timeout


@pytest.mark.parametrize("timeout", [4, 7201])
def test_timeout_outside_its_range_is_not_taken(tmp_path, timeout):
    # Arrange
    config_file = auto_off_config(tmp_path, f"CONFIG_AUTO_OFF=y\nCONFIG_AUTO_OFF_TIMEOUT={timeout}\n")

    # Act
    values = features(config_file)

    # Assert
    assert 5 <= values["AUTO_OFF_TIMEOUT"] <= 7200
