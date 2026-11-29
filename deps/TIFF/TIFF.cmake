find_package(OpenGL QUIET REQUIRED)

bambustudio_add_cmake_project(TIFF
    # download.osgeo.org returned HTTP errors on CI (Nov 2026); fall back to the official libtiff
    # GitLab archive of the same tag. No URL_HASH because the two archives differ byte for byte.
    URL https://download.osgeo.org/libtiff/tiff-4.1.0.zip https://gitlab.com/libtiff/libtiff/-/archive/v4.1.0/libtiff-v4.1.0.zip
    DEPENDS ${ZLIB_PKG} ${PNG_PKG} ${JPEG_PKG}
    CMAKE_ARGS
        -DCMAKE_POLICY_VERSION_MINIMUM=3.5
        -Dlzma:BOOL=OFF
        -Dwebp:BOOL=OFF
        -Djbig:BOOL=OFF
        -Dzstd:BOOL=OFF
        -Dpixarlog:BOOL=OFF
)
