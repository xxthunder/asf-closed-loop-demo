"""The selftests of build.sh and the gate report pytest's verdict through their exit code.

Each test runs the real build.sh and the real pytest in a throwaway project.
"""

import os
import shlex
import shutil
import subprocess
import sys
from pathlib import Path

import pytest

pytestmark = [
    pytest.mark.unittests,
    pytest.mark.gate_develop_pr,
    pytest.mark.gate_develop_push,
    pytest.mark.gate_develop_nightly,
    pytest.mark.gate_release_pr,
    pytest.mark.gate_release,
    pytest.mark.skipif(sys.platform == "win32", reason="build.sh is a Bash script"),
]

REPOSITORY = Path(__file__).parents[1]
PYTHON = shlex.quote(sys.executable)

PASSING_TEST = """
import pytest

@pytest.mark.gate_develop_pr
def test_sample():
    assert True
"""

FAILING_TEST = """
import pytest

@pytest.mark.gate_develop_pr
def test_sample():
    assert False
"""

FIXTURE_ERROR_TEST = """
import pytest

@pytest.fixture
def broken():
    raise RuntimeError("broken fixture")

@pytest.mark.gate_develop_pr
def test_sample(broken):
    pass
"""

IMPORT_ERROR_TEST = """
import does_not_exist
import pytest

@pytest.mark.gate_develop_pr
def test_sample():
    pass
"""

UNMARKED_TEST = """
def test_sample():
    assert True
"""


@pytest.fixture
def project(tmp_path):
    """A project with the repository's build.sh and gate, without a Python environment."""
    (tmp_path / "scripts").mkdir()
    shutil.copy(REPOSITORY / "build.sh", tmp_path / "build.sh")
    shutil.copy(REPOSITORY / "scripts" / "gate", tmp_path / "scripts" / "gate")
    (tmp_path / "pytest.ini").write_text("[pytest]\nmarkers =\n    gate_develop_pr: sample gate\n")
    return tmp_path


def add_executable(path: Path, script: str) -> None:
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(f"#!/bin/bash\n{script}\n")
    path.chmod(0o755)


def add_venv(project: Path) -> None:
    add_executable(project / ".venv" / "bin" / "python", f'exec {PYTHON} "$@"')


def add_poetry(project: Path) -> None:
    """A poetry that only knows 'poetry run pytest'."""
    add_executable(
        project / "bin" / "poetry",
        f'[ "$1 $2" = "run pytest" ] || exit 64\nshift 2\nexec {PYTHON} -m pytest "$@"',
    )


def add_pytest_on_path(project: Path) -> None:
    add_executable(project / "bin" / "pytest", f'exec {PYTHON} -m pytest "$@"')


def add_installing_poetry(project: Path) -> None:
    """A poetry that stands in for the installation and does nothing else."""
    add_executable(
        project / "bin" / "poetry",
        'case "$1 $2 $3" in\n'
        '"install  " | "config "* | "run pypeline run") exit 0 ;;\n'
        "*) exit 64 ;;\n"
        "esac",
    )


def add_sample_test(project: Path, source: str) -> None:
    (project / "test_sample.py").write_text(source)


def run(project: Path, *command: str) -> subprocess.CompletedProcess:
    env = {key: value for key, value in os.environ.items() if key != "PYTEST_ADDOPTS"}
    env["PATH"] = f"{project / 'bin'}:/usr/bin:/bin"
    return subprocess.run(command, cwd=project, env=env, capture_output=True, text=True)


def run_selftests(project: Path) -> subprocess.CompletedProcess:
    return run(project, "./build.sh", "--selftests", "--marker", "gate_develop_pr")


def run_gate(project: Path) -> subprocess.CompletedProcess:
    return run(project, "scripts/gate")


def output(result: subprocess.CompletedProcess) -> str:
    return result.stdout + result.stderr


def test_all_tests_pass_exits_zero(project):
    # Arrange
    add_venv(project)
    add_sample_test(project, PASSING_TEST)

    # Act
    result = run_selftests(project)

    # Assert
    assert result.returncode == 0, output(result)


def test_failed_test_exits_with_pytest_code(project):
    # Arrange
    add_venv(project)
    add_sample_test(project, FAILING_TEST)

    # Act
    result = run_selftests(project)

    # Assert
    assert result.returncode == 1, output(result)


def test_fixture_error_exits_with_pytest_code(project):
    # Arrange
    add_venv(project)
    add_sample_test(project, FIXTURE_ERROR_TEST)

    # Act
    result = run_selftests(project)

    # Assert
    assert result.returncode == 1, output(result)


def test_import_error_exits_with_pytest_code(project):
    # Arrange
    add_venv(project)
    add_sample_test(project, IMPORT_ERROR_TEST)

    # Act
    result = run_selftests(project)

    # Assert
    assert result.returncode == 2, output(result)


def test_no_test_selected_exits_with_pytest_code(project):
    # Arrange
    add_venv(project)
    add_sample_test(project, UNMARKED_TEST)

    # Act
    result = run_selftests(project)

    # Assert
    assert result.returncode == 5, output(result)


def test_failed_test_still_writes_junit_report(project):
    # Arrange
    add_venv(project)
    add_sample_test(project, FAILING_TEST)

    # Act
    result = run_selftests(project)

    # Assert
    assert result.returncode == 1, output(result)
    report = (project / "test" / "output" / "test-report.xml").read_text()
    assert 'failures="1"' in report, output(result)


def test_failed_test_through_poetry_exits_with_pytest_code(project):
    # Arrange
    add_poetry(project)
    add_sample_test(project, FAILING_TEST)

    # Act
    result = run_selftests(project)

    # Assert
    assert result.returncode == 1, output(result)


def test_failed_test_through_pytest_on_path_exits_with_pytest_code(project):
    # Arrange
    add_pytest_on_path(project)
    add_sample_test(project, FAILING_TEST)

    # Act
    result = run_selftests(project)

    # Assert
    assert result.returncode == 1, output(result)


def test_gate_is_red_on_failed_test(project):
    # Arrange
    add_venv(project)
    add_installing_poetry(project)
    add_sample_test(project, FAILING_TEST)

    # Act
    result = run_gate(project)

    # Assert
    assert result.returncode == 1, output(result)


def test_gate_is_green_when_all_tests_pass(project):
    # Arrange
    add_venv(project)
    add_installing_poetry(project)
    add_sample_test(project, PASSING_TEST)

    # Act
    result = run_gate(project)

    # Assert
    assert result.returncode == 0, output(result)
