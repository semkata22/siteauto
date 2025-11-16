# AI Models

set(AI_MODELS_SOURCES
    AIModelManager.cpp
    AIModel.cpp
)

set(AI_MODELS_HEADERS
    AIModelManager.h
    AIModel.h
)

add_library(ai_models STATIC
    ${AI_MODELS_SOURCES}
    ${AI_MODELS_HEADERS}
)

target_include_directories(ai_models PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(ai_models PUBLIC
    core_utilities
)

