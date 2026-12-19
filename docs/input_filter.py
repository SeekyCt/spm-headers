import re
from argparse import ArgumentParser
from pathlib import Path
from sys import stdout

from pygments import lex
from pygments.lexers import CppLexer
from pygments.token import Comment, String

parser = ArgumentParser()
parser.add_argument('path', type=Path)
args = parser.parse_args()

source = args.path.read_text()

def process(value: str) -> str:
    return re.sub(r"EVT_DECLARE_USER_FUNC", "/** @ingroup user_func */ EVT_DECLARE_USER_FUNC", value)

for token_type, value in lex(source, CppLexer()):
    if (token_type not in Comment) and (token_type not in String):
        value = process(value)

    stdout.write(value)
