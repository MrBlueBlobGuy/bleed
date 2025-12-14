import urllib.parse
import urllib.request
import zipfile
import io
import os

GLAD_URL = "https://glad.dav1d.de/generate"

PARAMS = {
    "language": "c",
    "specification": "gl",
    "profile": "core",
    "api": "gl=3.3",
    "loader": "on"
}

OUTPUT_DIR = os.path.join("external", "glad")

CMAKELISTS_CONTENT = """\
cmake_minimum_required(VERSION 3.10)

add_library(glad STATIC
    src/glad.c
)

target_include_directories(glad PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)
"""


def download_glad():
    data = urllib.parse.urlencode(PARAMS).encode("utf-8")

    req = urllib.request.Request(
        GLAD_URL,
        data=data,
        method="POST",
        headers={
            "Content-Type": "application/x-www-form-urlencoded"
        }
    )

    with urllib.request.urlopen(req) as response:
        zip_data = response.read()

    with zipfile.ZipFile(io.BytesIO(zip_data)) as z:
        z.extractall(OUTPUT_DIR)


def write_cmakelists():
    path = os.path.join(OUTPUT_DIR, "CMakeLists.txt")
    with open(path, "w", encoding="utf-8") as f:
        f.write(CMAKELISTS_CONTENT)


if __name__ == "__main__":
    os.makedirs(OUTPUT_DIR, exist_ok=True)
    download_glad()
    write_cmakelists()
