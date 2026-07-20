cmake_minimum_required(VERSION 3.15)

if(NOT DEFINED STM32W_SDK_ROOT)
    if(DEFINED ENV{STM32W_SDK_ROOT})
        set(STM32W_SDK_ROOT $ENV{STM32W_SDK_ROOT})
    else()
        message(FATAL_ERROR "STM32W_SDK_ROOT environment variable is not set")
    endif()
endif()

if(NOT EXISTS "${STM32W_SDK_ROOT}")
    message(FATAL_ERROR "STM32W_SDK_ROOT path does not exist: ${STM32W_SDK_ROOT}")
endif()

project(base-station C CXX ASM)

set(CMAKE_C_STANDARD 11)

set(MCU_FLAGS
    -mcpu=cortex-m0plus
    -mfloat-abi=soft
    -mthumb
)

add_compile_options("$<$<COMPILE_LANGUAGE:C>:-Wall;-g3;-DSTM32WL3XX;-DUSE_HAL_DRIVER;-O0;-ffunction-sections;-fdata-sections;-fstack-usage;-fcyclomatic-complexity;--specs=nano.specs;${MCU_FLAGS}>")

add_compile_options("$<$<COMPILE_LANGUAGE:ASM>:-c;-x;assembler-with-cpp;-g3;--specs=nano.specs;${MCU_FLAGS}>")

add_link_options(
    ${MCU_FLAGS}
    --specs=nano.specs
    --specs=nosys.specs
    -Wl,-Map=${PROJECT_BINARY_DIR}/${PROJECT_NAME}.map
    -Wl,--gc-sections
    -static
    -Wl,--start-group
    -lc
    -lm
    -Wl,--end-group
    -T${CMAKE_CURRENT_SOURCE_DIR}/STM32WL33CCVX_FLASH.ld
)

include_directories(include)
include_directories(${STM32W_SDK_ROOT}/Drivers/STM32WL3x_HAL_Driver/Inc)
include_directories(${STM32W_SDK_ROOT}/Drivers/STM32WL3x_HAL_Driver/Inc/Legacy)
include_directories(${STM32W_SDK_ROOT}/Drivers/CMSIS/Device/ST/STM32WL3X/Include)
include_directories(${STM32W_SDK_ROOT}/Drivers/CMSIS/Include)

set(SOURCES
    src/startup_stm32wl33ccvx.s
    src/main.c
    src/stm32wl3x_hal_msp.c
    src/stm32wl3x_it.c
    src/system_stm32wl3x.c
    src/syscalls.c
    src/sysmem.c
    src/crc_4wkup_rf.c
    ${STM32W_SDK_ROOT}/Drivers/STM32WL3x_HAL_Driver/Src/stm32wl3x_hal.c
    ${STM32W_SDK_ROOT}/Drivers/STM32WL3x_HAL_Driver/Src/stm32wl3x_hal_cortex.c
    ${STM32W_SDK_ROOT}/Drivers/STM32WL3x_HAL_Driver/Src/stm32wl3x_hal_cryp.c
    ${STM32W_SDK_ROOT}/Drivers/STM32WL3x_HAL_Driver/Src/stm32wl3x_hal_cryp_ex.c
    ${STM32W_SDK_ROOT}/Drivers/STM32WL3x_HAL_Driver/Src/stm32wl3x_hal_gpio.c
    ${STM32W_SDK_ROOT}/Drivers/STM32WL3x_HAL_Driver/Src/stm32wl3x_hal_mrsubg.c
    ${STM32W_SDK_ROOT}/Drivers/STM32WL3x_HAL_Driver/Src/stm32wl3x_hal_pwr.c
    ${STM32W_SDK_ROOT}/Drivers/STM32WL3x_HAL_Driver/Src/stm32wl3x_hal_pwr_ex.c
    ${STM32W_SDK_ROOT}/Drivers/STM32WL3x_HAL_Driver/Src/stm32wl3x_hal_rcc.c
    ${STM32W_SDK_ROOT}/Drivers/STM32WL3x_HAL_Driver/Src/stm32wl3x_hal_rcc_ex.c
    ${STM32W_SDK_ROOT}/Drivers/STM32WL3x_HAL_Driver/Src/stm32wl3x_hal_tim.c
    ${STM32W_SDK_ROOT}/Drivers/STM32WL3x_HAL_Driver/Src/stm32wl3x_hal_tim_ex.c
    ${STM32W_SDK_ROOT}/Drivers/STM32WL3x_HAL_Driver/Src/stm32wl3x_hal_uart.c
    ${STM32W_SDK_ROOT}/Drivers/STM32WL3x_HAL_Driver/Src/stm32wl3x_hal_uart_ex.c
    ${STM32W_SDK_ROOT}/Drivers/STM32WL3x_HAL_Driver/Src/stm32wl3x_hal_rtc.c
    ${STM32W_SDK_ROOT}/Drivers/STM32WL3x_HAL_Driver/Src/stm32wl3x_hal_rtc_ex.c
    ${STM32W_SDK_ROOT}/Drivers/STM32WL3x_HAL_Driver/Src/stm32wl3x_hal_rng.c
    ${STM32W_SDK_ROOT}/Drivers/STM32WL3x_HAL_Driver/Src/stm32wl3x_hal_lpawur.c
    ${STM32W_SDK_ROOT}/Drivers/STM32WL3x_HAL_Driver/Src/stm32wl3x_ll_utils.c
)

add_executable(${PROJECT_NAME}.elf ${SOURCES})
