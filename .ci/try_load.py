import importlib.util
from pathlib import Path

SCRIPTPATH = Path(__file__).parent.absolute()

# def get_version() -> GaeaVersion:


module_name = "gaea_scm"
spec = importlib.util.spec_from_file_location(module_name, SCRIPTPATH.joinpath(module_name + ".py"))
module = importlib.util.module_from_spec(spec)
spec.loader.exec_module(module)

get_scm_version = getattr(module,"get_scm_version")

print(get_scm_version())
