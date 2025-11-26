cc_library(
    name = "opencv",
    srcs = glob([
        "lib/*.so*",
    ]),
    hdrs = glob([
        "include/opencv4/**/*.hpp",
        "include/opencv4/**/*.h",
    ]),
    includes = ["include/opencv4"],   # <-- critical fix
    visibility = ["//visibility:public"],
    linkopts = [
        "-lopencv_core",
        "-lopencv_imgproc",
        "-lopencv_highgui",
        "-lopencv_imgcodecs",
    ],
)
