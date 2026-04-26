add_library(lorasendcommand STATIC
    Src/LoraSend.c
    #Src/retarget.c
    #Src/printITM.c

)

target_link_libraries(lorasendcommand PUBLIC 
stm32cubemx
utilities
)

target_include_directories(lorasendcommand PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/Inc
)