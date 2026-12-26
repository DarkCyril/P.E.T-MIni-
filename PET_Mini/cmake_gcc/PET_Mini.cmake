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
    "../${COPIED_SDK_PATH}/platform_core/platform/emlib/src/em_eusart.c"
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

# BEGIN_SIMPLICITY_STUDIO_METADATA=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=END_SIMPLICITY_STUDIO_METADATA