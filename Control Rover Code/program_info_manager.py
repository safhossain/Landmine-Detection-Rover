import os
from utils import clean_jsonc_file
from json import loads

current_directory = os.path.dirname(os.path.realpath(__file__))

with open(os.path.join(current_directory, "program_info.jsonc")) as f:
    file_data = f.read()
    jsonc_to_json = clean_jsonc_file(file_data)

    controller_mapping = loads(jsonc_to_json)

    # thresholds to detect movement in the controllers
    X_AXIS_THRESHOLD = controller_mapping["X_AXIS_THRESHOLD"]
    Y_AXIS_THRESHOLD = controller_mapping["Y_AXIS_THRESHOLD"]
