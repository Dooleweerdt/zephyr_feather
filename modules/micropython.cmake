add_library(usermod_nrfx INTERFACE)

target_sources(usermod_nrfx INTERFACE
    ${CMAKE_CURRENT_LIST_DIR}/nrfx_timer.c
)

target_include_directories(usermod_nrfx INTERFACE
    ${CMAKE_CURRENT_LIST_DIR}
)

target_link_libraries(usermod INTERFACE usermod_nrfx)