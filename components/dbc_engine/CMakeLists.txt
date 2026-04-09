idf_component_register(SRCS "dbc_tasks.c" "demo.c"
                    INCLUDE_DIRS "include"
                    PRIV_INCLUDE_DIRS "."
                    REQUIRES freertos twai_driver log driver esp_event)

# Add custom command to generate C code from DBC using cantools
add_custom_command(
    OUTPUT ${CMAKE_CURRENT_SOURCE_DIR}/demo.c ${CMAKE_CURRENT_SOURCE_DIR}/demo.h
    COMMAND python -m cantools generate_c_source ${CMAKE_CURRENT_SOURCE_DIR}/demo.dbc
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
    DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/demo.dbc
    COMMENT "Generating C source from demo.dbc using cantools"
)

# Ensure the generation happens before compiling the component
set_property(SOURCE dbc_tasks.c APPEND PROPERTY OBJECT_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/demo.c)
