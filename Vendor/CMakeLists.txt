include(FetchContent)

FetchContent_Declare(
        Limine_prebuilt
        URL "https://github.com/Limine-Bootloader/Limine/releases/download/v12.5.2/limine-binary.tar.gz"
        URL_HASH "SHA256=4c760c09c53560d859b362319a3dc63b79cca3d47f35d69ab0106a13b8057055"
        DOWNLOAD_EXTRACT_TIMESTAMP NEW
)

FetchContent_MakeAvailable(Limine_prebuilt)

set(ENV{LIMINE_DIR} ${CMAKE_BINARY_DIR}/_deps/limine_prebuilt-src)