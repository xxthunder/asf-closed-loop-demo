"""Check that a variant builds exactly the components its test lists."""

import json
from pathlib import Path


def assert_builds_exactly(build_dir: Path, components: list[str]) -> None:
    """Assert that the components with reports in the build are exactly the listed components.

    build_dir is the build directory of the test/Debug reports build of one variant. Its
    reports/config.json marks each component that the variant's test lists with has_reports.
    """
    config_path = Path(build_dir) / "reports/config.json"
    config = json.loads(config_path.read_text(encoding="utf-8"))
    built = {c["path"] for c in config["components_info"] if c["has_reports"]}
    listed = set(components)
    assert built == listed, f"{build_dir}: the built components differ from the components list: missing {sorted(listed - built)}, extra {sorted(built - listed)}"
