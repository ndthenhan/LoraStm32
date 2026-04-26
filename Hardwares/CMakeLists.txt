# App/CMakeLists.txt
# High-level application layer

# 1. Add all submodules inside App/
add_subdirectory(Lora)
#add_subdirectory(PrintUART)
#add_subdirectory(App2)
# add_subdirectory(App3)
# add_subdirectory(App4)
# ...

# 2. Create a combined "app_layer" interface library
#    This represents the entire application layer.
add_library(hardwares INTERFACE)

# 3. Link all App modules into the app_layer
target_link_libraries(hardwares INTERFACE
     lorasendcommand
    # app2
    # app3
    # app4
)

# 4. Export include paths for the whole App layer (optional)
target_include_directories(hardwares INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}
)

# 5. Inherit HAL/CMSIS (optional but recommended)
target_link_libraries(hardwares INTERFACE
    stm32cubemx
)