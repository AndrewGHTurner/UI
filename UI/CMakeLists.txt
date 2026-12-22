add_library(UI SHARED)

set_target_properties(UI PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${DLL_OUTPUT_DIR}"
)

target_compile_definitions(UI
    PRIVATE
        BUILDING_DLL
)

target_compile_features(UI PUBLIC cxx_std_17)


set(BUILD_SHARED_LIBS ON CACHE BOOL "Build shared libraries" FORCE)

add_subdirectory(
    "C:/Users/andre/Desktop/Volvox/thirdPartyLibraries/SFML-3.1.0"
    "${CMAKE_BINARY_DIR}/SFML"
)

target_link_libraries(UI 
    PUBLIC 
        SFML::Graphics
        SFML::Window
        SFML::System

    PRIVATE
        opengl32
        d2d1
        dwrite
        windowscodecs
        ole32
)

target_sources(UI
    PRIVATE
        src/AnimationManager.cpp
        src/CenterAligner.cpp
        src/CheckBox.cpp
        src/ColouredButton.cpp
        src/EText.cpp
        src/EvenList.cpp
        src/eventDispatchers.cpp
        src/horizontalSplitter.cpp
        src/horizontalExpanderBar.cpp
        src/ImageButton.cpp
        src/InputController.cpp
        src/Keyboard.cpp
        src/Label.cpp
        src/LabelGenerator.cpp
        src/LabelledCheckBox.cpp
        src/LineChart.cpp
        src/mouse.cpp
        src/Page.cpp
        src/PageSwitcher.cpp
        src/pch.cpp
        src/ProgressBar.cpp
        src/ProportionalSpacedList.cpp
        src/ReservedArea.cpp
        src/Scroll.cpp
        src/SplitterHandle.cpp
        src/StaticList.cpp
        src/TextBox.cpp
        src/TextButton.cpp
        src/TreeNode.cpp
        src/UI.cpp
    PUBLIC
        FILE_SET uiHeaders
        TYPE HEADERS
        BASE_DIRS
            include
        FILES
            include/Animation.h
            include/AnimationManager.h

            include/treeClasses/Box.h
            include/treeClasses/Branch.h
            include/treeClasses/Leaf.h

            include/CallbackLambdaHolders.h
            include/CallbackRegistry.h
            
            
            
            include/EText.h
            include/ETextContainer.h
            
            include/EventType.h
            include/Facade.h

            include/layouts/HorizontalExpanderBar.h
            include/layouts/EvenList.h
            include/layouts/HorizontalSplitter.h
            include/layouts/scroll.h

            include/widgets/ImageButton.h
            include/widgets/Label.h
            include/widgets/ProgressBar.h
            include/widgets/ColouredButton.h
            include/widgets/CheckBox.h
            include/widgets/ColouredBox.h
            include/widgets/labelledCheckBox.h

            include/InputController.h

            include/fluents/InteractiveFluent.h
            include/fluents/LinearListFluent.h
            include/fluents/LabelFluent.h

            include/LabelGenerator.h
            
            
            include/LineChart.h
            include/main.h
            include/Page.h
            include/PageSwitcher.h
            include/page_DLL_Interface.h
            include/pch.h
            
            include/Properties.h
            include/ProportionalSpacedList.h
            include/Proportioned.h
            include/ReservedArea.h
            include/resource.h
            include/SizePolicy.h
            include/SplitterHandle.h
            include/StaticList.h
            include/TextBox.h
            include/TextButton.h
            include/TreeHolder.h
            include/TreeNode.h
            include/UI.h
            include/UI_DLL_Interface.h
            include/VirtualBranch.h
            include/VirtualVertical.h
)