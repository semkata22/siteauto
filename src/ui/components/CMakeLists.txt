# UI Components

set(UI_COMPONENTS_SOURCES
    WaveformViewer.cpp
    ControlPanel.cpp
)

set(UI_COMPONENTS_HEADERS
    WaveformViewer.h
    ControlPanel.h
)

add_library(ui_components STATIC
    ${UI_COMPONENTS_SOURCES}
    ${UI_COMPONENTS_HEADERS}
)

target_include_directories(ui_components PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(ui_components PUBLIC
    ui_lookandfeel
)

# Link JUCE modules
if(TARGET juce::juce_core)
    target_link_libraries(ui_components PUBLIC 
        juce::juce_gui_basics
        juce::juce_graphics
        juce::juce_core
    )
endif()

