import re


def clean_jsonc_file(file_data):
    """
        removes the c-like comments from the jsonc file using regex
    Args:
        file_data (str): text from the jsonc file

    Returns:
        str: text from the jsonc file without the c-like comments
    """
    file_data = re.sub(
        r'/\*[\s\S]*?\*/',  # remove all text between /* and */ including /* and */
        "",
        re.sub(r'//.*', "", file_data, flags=re.MULTILINE),  # remove the text starting // till the line break
        flags=re.DOTALL,
    )
    return file_data
