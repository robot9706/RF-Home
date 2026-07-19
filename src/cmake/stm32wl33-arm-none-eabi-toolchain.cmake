if(NOT DEFINED STM32W_ARM_NONEABI_TOOLCHAIN)
    if(DEFINED ENV{STM32W_ARM_NONEABI_TOOLCHAIN})
        set(STM32W_ARM_NONEABI_TOOLCHAIN $ENV{STM32W_ARM_NONEABI_TOOLCHAIN})
    else()
        message(FATAL_ERROR "STM32W_ARM_NONEABI_TOOLCHAIN path does not exist. Set it to the stm32cube ide externaltools.gnu-tools-for-stm32 package location")
    endif()
endif()

if(NOT EXISTS "${STM32W_ARM_NONEABI_TOOLCHAIN}")
    message(FATAL_ERROR "STM32W_ARM_NONEABI_TOOLCHAIN path does not exist. Set it to the stm32cube ide externaltools.gnu-tools-for-stm32 package location")
endif()

set(CMAKE_SYSTEM_NAME Generic)
set(CMAKE_SYSTEM_PROCESSOR arm)

set(TOOLCHAIN_PREFIX arm-none-eabi-)

set(CMAKE_C_COMPILER $ENV{STM32W_ARM_NONEABI_TOOLCHAIN}/tools/bin/arm-none-eabi-gcc.exe)
set(CMAKE_CXX_COMPILER $ENV{STM32W_ARM_NONEABI_TOOLCHAIN}/tools/bin/arm-none-eabi-g++.exe)
set(CMAKE_ASM_COMPILER $ENV{STM32W_ARM_NONEABI_TOOLCHAIN}/tools/bin/arm-none-eabi-gcc.exe) # Use GCC for ASM so the file passes through the proper preprocessor
set(CMAKE_OBJCOPY $ENV{STM32W_ARM_NONEABI_TOOLCHAIN}/tools/bin/arm-none-eabi-objcopy.exe)
set(CMAKE_SIZE $ENV{STM32W_ARM_NONEABI_TOOLCHAIN}/tools/bin/arm-none-eabi-size.exe)

set(CMAKE_FIND_ROOT_PATH_MODE_PROGRAM NEVER)
set(CMAKE_FIND_ROOT_PATH_MODE_LIBRARY ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_INCLUDE ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_PACKAGE ONLY)

set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)
