import json

import pytest
from variant_components import assert_builds_exactly

pytestmark = [
    pytest.mark.reports,
    pytest.mark.gate_develop_pr,
    pytest.mark.gate_develop_push,
    pytest.mark.gate_develop_nightly,
    pytest.mark.gate_release_pr,
    pytest.mark.gate_release,
]


def component(path: str, has_reports: bool) -> dict:
    return {"name": path.replace("/", "_"), "path": path, "has_reports": "True" if has_reports else ""}


def write_config(build_dir, components_info: list[dict]) -> None:
    reports = build_dir / "reports"
    reports.mkdir(parents=True)
    (reports / "config.json").write_text(json.dumps({"components_info": components_info}), encoding="utf-8")


def test_passes_when_the_built_components_match_the_list(tmp_path):
    # Arrange
    write_config(
        tmp_path,
        [
            component("components/rte", has_reports=False),
            component("components/light_controller", has_reports=True),
            component("components/power_button", has_reports=True),
        ],
    )

    # Act
    assert_builds_exactly(tmp_path, ["components/power_button", "components/light_controller"])

    # Assert: no AssertionError


def test_fails_and_names_a_component_the_list_does_not_name(tmp_path):
    # Arrange
    write_config(
        tmp_path,
        [
            component("components/light_controller", has_reports=True),
            component("components/auto_off", has_reports=True),
        ],
    )

    # Act
    with pytest.raises(AssertionError) as error:
        assert_builds_exactly(tmp_path, ["components/light_controller"])

    # Assert
    message = str(error.value)
    assert "extra" in message
    assert "components/auto_off" in message
    assert "components/light_controller" not in message


def test_fails_and_names_a_listed_component_the_build_lacks(tmp_path):
    # Arrange
    write_config(
        tmp_path,
        [
            component("components/light_controller", has_reports=True),
            component("components/brightness_controller", has_reports=False),
        ],
    )

    # Act
    with pytest.raises(AssertionError) as error:
        assert_builds_exactly(tmp_path, ["components/light_controller", "components/brightness_controller"])

    # Assert
    message = str(error.value)
    assert "missing" in message
    assert "components/brightness_controller" in message


def test_names_missing_and_extra_components_together(tmp_path):
    # Arrange
    write_config(tmp_path, [component("components/auto_off", has_reports=True)])

    # Act
    with pytest.raises(AssertionError) as error:
        assert_builds_exactly(tmp_path, ["components/power_button"])

    # Assert
    message = str(error.value)
    assert "missing" in message and "components/power_button" in message
    assert "extra" in message and "components/auto_off" in message
