add_executable(TestUI)

set_target_properties(TestUI PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${EXE_OUTPUT_DIR}"
)

target_link_libraries(TestUI
    PRIVATE
        UI
)

target_compile_features(TestUI PRIVATE cxx_std_17)

target_sources(TestUI
    PRIVATE
        src/HorizontalOrVerrtical.cpp
        src/main.cpp
    PUBLIC
        FILE_SET testUI_headers
        TYPE HEADERS
        BASE_DIRS
            include
        FILES
            include/chartPage.h
            include/ListLayoutDemoPage.h
            include/page1.h
            include/page2.h
            include/page3.h
            include/PageTypes.h
            include/TextJustificationPage.h
)