cmake_minimum_required(VERSION 3.20)

set(CMAKE_TOOLCHAIN_FILE
    "${CMAKE_CURRENT_LIST_DIR}/cmake/arm-none-eabi.cmake"
    CACHE FILEPATH "Toolchain file for the ARM bare-metal target"
)

project(POV-clock LANGUAGES C CXX ASM)

set(EXECUTABLE_NAME ${PROJECT_NAME}.elf)

# Update this to match the exact linker script from your SDK's gcc/ folder
set(LINKER_SCRIPT ${CMAKE_SOURCE_DIR}/device/mkl16z4/gcc/MKL16Z128xxx4_flash.ld)

set(MCU_FLAGS
    -mcpu=cortex-m0plus
    -mthumb
    -mfloat-abi=soft
)

add_executable(${EXECUTABLE_NAME}
    # Device startup and clock initialization
    device/mkl16z4/gcc/startup_MKL16Z4.S
    device/mkl16z4/system_MKL16Z4.c

    # Application sources
    src/dADC.cpp
    src/dLED.cpp
    src/dROT.cpp
    src/dUART.cpp
    src/dPOV.cpp
    src/dRTC.cpp
    src/interrupts.cpp
    src/main.cpp
)

target_include_directories(${EXECUTABLE_NAME}
    PRIVATE
        src
)

target_include_directories(${EXECUTABLE_NAME} SYSTEM PRIVATE
        device/cmsis/Include
        device/mkl16z4
)

# Update CPU_MKL16Z... to match your exact part number (check fsl_device_registers.h)
target_compile_definitions(${EXECUTABLE_NAME} PRIVATE
    CPU_MKL16Z128VLH4
    $<$<CONFIG:Debug>:DEBUG>
)

target_compile_options(${EXECUTABLE_NAME} PRIVATE
    ${MCU_FLAGS}
    -Wall
    -Wextra
    -ffunction-sections
    -fdata-sections
    $<$<COMPILE_LANGUAGE:C>:-std=c11>
    $<$<CONFIG:Debug>:-O0 -g3>
    $<$<CONFIG:Release>:-Os -g>
)

target_link_options(${EXECUTABLE_NAME} PRIVATE
    ${MCU_FLAGS}
    -T${LINKER_SCRIPT}
    --specs=nano.specs
    --specs=nosys.specs
    -Wl,--gc-sections
    -Wl,-Map=${CMAKE_BINARY_DIR}/${PROJECT_NAME}.map
)

# Print flash/RAM usage and generate .bin/.hex files after every build
add_custom_command(TARGET ${EXECUTABLE_NAME} POST_BUILD
    COMMAND ${CMAKE_SIZE} $<TARGET_FILE:${EXECUTABLE_NAME}>
    COMMAND ${CMAKE_OBJCOPY} -O binary $<TARGET_FILE:${EXECUTABLE_NAME}> ${CMAKE_BINARY_DIR}/${PROJECT_NAME}.bin
    COMMAND ${CMAKE_OBJCOPY} -O ihex   $<TARGET_FILE:${EXECUTABLE_NAME}> ${CMAKE_BINARY_DIR}/${PROJECT_NAME}.hex
)