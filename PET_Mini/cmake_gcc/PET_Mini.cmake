####################################################################
# Automatically-generated file. Do not edit!                       #
####################################################################

set(SDK_PATH "C:/Users/fcyri/.silabs/slt/installs/conan/p/simplf21f16a407b39/p")
set(COPIED_SDK_PATH "simplicity_sdk_2026.6.2")
set(PKG_PATH "C:/Users/fcyri/.silabs/slt/installs")

add_library(slc OBJECT
    "../${COPIED_SDK_PATH}/platform_core/app/common/util/app_timer/bm/app_timer.c"
    "../${COPIED_SDK_PATH}/platform_core/platform/common/src/sl_assert.c"
    "../${COPIED_SDK_PATH}/platform_core/platform/common/src/sl_core_cortexm.c"
    "../${COPIED_SDK_PATH}/platform_core/platform/common/src/sl_syscalls.c"
    "../${COPIED_SDK_PATH}/platform_core/platform/Device/SiliconLabs/EFR32MG24/Source/startup_efr32mg24.c"
    "../${COPIED_SDK_PATH}/platform_core/platform/Device/SiliconLabs/EFR32MG24/Source/system_efr32mg24.c"
    "../${COPIED_SDK_PATH}/platform_core/platform/driver/gpio/src/sl_gpio.c"
    "../${COPIED_SDK_PATH}/platform_core/platform/emlib/src/em_burtc.c"
    "../${COPIED_SDK_PATH}/platform_core/platform/emlib/src/em_cmu.c"
    "../${COPIED_SDK_PATH}/platform_core/platform/emlib/src/em_emu.c"
    "../${COPIED_SDK_PATH}/platform_core/platform/emlib/src/em_gpio.c"
    "../${COPIED_SDK_PATH}/platform_core/platform/emlib/src/em_msc.c"
    "../${COPIED_SDK_PATH}/platform_core/platform/emlib/src/em_prs.c"
    "../${COPIED_SDK_PATH}/platform_core/platform/emlib/src/em_system.c"
    "../${COPIED_SDK_PATH}/platform_core/platform/emlib/src/em_timer.c"
    "../${COPIED_SDK_PATH}/platform_core/platform/peripheral/src/sl_hal_gpio.c"
    "../${COPIED_SDK_PATH}/platform_core/platform/peripheral/src/sl_hal_syscfg.c"
    "../${COPIED_SDK_PATH}/platform_core/platform/peripheral/src/sl_hal_sysrtc.c"
    "../${COPIED_SDK_PATH}/platform_core/platform/peripheral/src/sl_hal_sysrtc_subsystem.c"
    "../${COPIED_SDK_PATH}/platform_core/platform/peripheral/src/sl_hal_system.c"
    "../${COPIED_SDK_PATH}/platform_core/platform/service/clock_manager/src/sl_clock_manager.c"
    "../${COPIED_SDK_PATH}/platform_core/platform/service/clock_manager/src/sl_clock_manager_hal_s2.c"
    "../${COPIED_SDK_PATH}/platform_core/platform/service/clock_manager/src/sl_clock_manager_init.c"
    "../${COPIED_SDK_PATH}/platform_core/platform/service/clock_manager/src/sl_clock_manager_init_hal_s2.c"
    "../${COPIED_SDK_PATH}/platform_core/platform/service/device_init/src/sl_device_init_dcdc_s2.c"
    "../${COPIED_SDK_PATH}/platform_core/platform/service/device_init/src/sl_device_init_emu_s2.c"
    "../${COPIED_SDK_PATH}/platform_core/platform/service/device_manager/clocks/sl_device_clock_efr32xg24.c"
    "../${COPIED_SDK_PATH}/platform_core/platform/service/device_manager/devices/sl_device_peripheral_hal_efr32xg24.c"
    "../${COPIED_SDK_PATH}/platform_core/platform/service/device_manager/dma/sl_device_dma_s2.c"
    "../${COPIED_SDK_PATH}/platform_core/platform/service/device_manager/src/sl_device_clock.c"
    "../${COPIED_SDK_PATH}/platform_core/platform/service/device_manager/src/sl_device_dma.c"
    "../${COPIED_SDK_PATH}/platform_core/platform/service/device_manager/src/sl_device_gpio.c"
    "../${COPIED_SDK_PATH}/platform_core/platform/service/device_manager/src/sl_device_peripheral.c"
    "../${COPIED_SDK_PATH}/platform_core/platform/service/interrupt_manager/src/sl_interrupt_manager_cortexm.c"
    "../${COPIED_SDK_PATH}/platform_core/platform/service/memory_manager/src/sl_memory_manager_region.c"
    "../${COPIED_SDK_PATH}/platform_core/platform/service/sl_main/src/sl_main_init.c"
    "../${COPIED_SDK_PATH}/platform_core/platform/service/sl_main/src/sl_main_init_memory.c"
    "../${COPIED_SDK_PATH}/platform_core/platform/service/sl_main/src/sl_main_process_action.c"
    "../${COPIED_SDK_PATH}/platform_core/platform/service/sleeptimer/src/sl_sleeptimer.c"
    "../${COPIED_SDK_PATH}/platform_core/platform/service/sleeptimer/src/sl_sleeptimer_hal_burtc.c"
    "../${COPIED_SDK_PATH}/platform_core/platform/service/sleeptimer/src/sl_sleeptimer_hal_sysrtc.c"
    "../${COPIED_SDK_PATH}/platform_core/platform/service/sleeptimer/src/sl_sleeptimer_hal_timer.c"
    "../app.c"
    "../autogen/sl_event_handler.c"
    "../main.c"
)

target_include_directories(slc PUBLIC
   "../config"
   "../autogen"
   "../."
    "../${COPIED_SDK_PATH}/platform_core/platform/Device/SiliconLabs/EFR32MG24/Include"
    "../${COPIED_SDK_PATH}/platform_core/app/common/util/app_timer"
    "../${COPIED_SDK_PATH}/platform_core/app/common/util/app_timer/bm"
    "../${COPIED_SDK_PATH}/platform_core/platform/common/inc"
    "../${COPIED_SDK_PATH}/platform_core/platform/service/clock_manager/inc"
    "../${COPIED_SDK_PATH}/platform_core/platform/service/clock_manager/src"
    "../${COPIED_SDK_PATH}/cmsis/Core/Include"
    "../${COPIED_SDK_PATH}/cmsis/Core/Include/m-profile"
    "../${COPIED_SDK_PATH}/cmsis/Core/Include/a-profile"
    "../${COPIED_SDK_PATH}/platform_core/platform/service/device_manager/inc"
    "../${COPIED_SDK_PATH}/platform_core/platform/service/device_init/inc"
    "../${COPIED_SDK_PATH}/platform_core/platform/emlib/inc"
    "../${COPIED_SDK_PATH}/platform_core/platform/driver/gpio/inc"
    "../${COPIED_SDK_PATH}/platform_core/platform/peripheral/inc"
    "../${COPIED_SDK_PATH}/platform_core/platform/service/interrupt_manager/inc"
    "../${COPIED_SDK_PATH}/platform_core/platform/service/interrupt_manager/src"
    "../${COPIED_SDK_PATH}/platform_core/platform/service/interrupt_manager/inc/arm"
    "../${COPIED_SDK_PATH}/platform_core/platform/service/memory_manager/inc"
    "../${COPIED_SDK_PATH}/platform_core/platform/service/sl_main/inc"
    "../${COPIED_SDK_PATH}/platform_core/platform/service/sl_main/src"
    "../${COPIED_SDK_PATH}/platform_core/platform/service/sleeptimer/inc"
    "../${COPIED_SDK_PATH}/platform_core/platform/service/sleeptimer/src"
)

target_compile_definitions(slc PUBLIC
    "DEBUG_EFM=1"
    "EFR32MG24B220F1536IM48=1"
    "SL_CODE_COMPONENT_SYSTEM=system"
    "SL_CODE_COMPONENT_CLOCK_MANAGER=clock_manager"
    "SL_COMPONENT_CATALOG_PRESENT=1"
    "SL_CODE_COMPONENT_DEVICE_PERIPHERAL=device_peripheral"
    "SL_CODE_COMPONENT_GPIO=gpio"
    "SL_CODE_COMPONENT_HAL_COMMON=hal_common"
    "SL_CODE_COMPONENT_HAL_GPIO=hal_gpio"
    "SL_CODE_COMPONENT_HAL_SYSRTC=hal_sysrtc"
    "SL_CODE_COMPONENT_INTERRUPT_MANAGER=interrupt_manager"
    "CMSIS_NVIC_VIRTUAL=1"
    "CMSIS_NVIC_VIRTUAL_HEADER_FILE=\"cmsis_nvic_virtual.h\""
    "SL_CODE_COMPONENT_CORE=core"
    "SL_CODE_COMPONENT_SLEEPTIMER=sleeptimer"
)

target_link_libraries(slc PUBLIC
    "-Wl,--start-group"
    "gcc"
    "c"
    "m"
    "nosys"
    "-Wl,--end-group"
)
target_compile_options(slc PUBLIC
    $<$<COMPILE_LANGUAGE:C>:-mcpu=cortex-m33>
    $<$<COMPILE_LANGUAGE:C>:-mthumb>
    $<$<COMPILE_LANGUAGE:C>:-mfpu=fpv5-sp-d16>
    $<$<COMPILE_LANGUAGE:C>:-mfloat-abi=hard>
    $<$<COMPILE_LANGUAGE:C>:-mcmse>
    $<$<COMPILE_LANGUAGE:C>:-Wall>
    $<$<COMPILE_LANGUAGE:C>:-Wextra>
    $<$<COMPILE_LANGUAGE:C>:-Os>
    $<$<COMPILE_LANGUAGE:C>:-fdata-sections>
    $<$<COMPILE_LANGUAGE:C>:-ffunction-sections>
    $<$<COMPILE_LANGUAGE:C>:-fomit-frame-pointer>
    $<$<COMPILE_LANGUAGE:C>:-g>
    $<$<COMPILE_LANGUAGE:C>:--specs=nano.specs>
    $<$<COMPILE_LANGUAGE:C>:-fno-lto>
    $<$<COMPILE_LANGUAGE:CXX>:-mcpu=cortex-m33>
    $<$<COMPILE_LANGUAGE:CXX>:-mthumb>
    $<$<COMPILE_LANGUAGE:CXX>:-mfpu=fpv5-sp-d16>
    $<$<COMPILE_LANGUAGE:CXX>:-mfloat-abi=hard>
    $<$<COMPILE_LANGUAGE:CXX>:-fno-rtti>
    $<$<COMPILE_LANGUAGE:CXX>:-fno-exceptions>
    $<$<COMPILE_LANGUAGE:CXX>:-mcmse>
    $<$<COMPILE_LANGUAGE:CXX>:-Wall>
    $<$<COMPILE_LANGUAGE:CXX>:-Wextra>
    $<$<COMPILE_LANGUAGE:CXX>:-Os>
    $<$<COMPILE_LANGUAGE:CXX>:-fdata-sections>
    $<$<COMPILE_LANGUAGE:CXX>:-ffunction-sections>
    $<$<COMPILE_LANGUAGE:CXX>:-fomit-frame-pointer>
    $<$<COMPILE_LANGUAGE:CXX>:-g>
    $<$<COMPILE_LANGUAGE:CXX>:--specs=nano.specs>
    $<$<COMPILE_LANGUAGE:CXX>:-fno-lto>
    $<$<COMPILE_LANGUAGE:ASM>:-mcpu=cortex-m33>
    $<$<COMPILE_LANGUAGE:ASM>:-mthumb>
    $<$<COMPILE_LANGUAGE:ASM>:-mfpu=fpv5-sp-d16>
    $<$<COMPILE_LANGUAGE:ASM>:-mfloat-abi=hard>
    "$<$<COMPILE_LANGUAGE:ASM>:SHELL:-x assembler-with-cpp>"
)

set(post_build_command )
set_property(TARGET slc PROPERTY C_STANDARD 17)
set_property(TARGET slc PROPERTY CXX_STANDARD 17)
set_property(TARGET slc PROPERTY CXX_EXTENSIONS OFF)

target_link_options(slc INTERFACE
    -mcpu=cortex-m33
    -mthumb
    -mfpu=fpv5-sp-d16
    -mfloat-abi=hard
    "-T${CMAKE_CURRENT_LIST_DIR}/../autogen/linkerfile.ld"
    --specs=nano.specs
    -Wl,-Map=$<TARGET_FILE_DIR:PET_Mini>/PET_Mini.map
    -fno-lto
    -Wl,--gc-sections
)

# BEGIN_SIMPLICITY_STUDIO_METADATA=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END_SIMPLICITY_STUDIO_METADATA