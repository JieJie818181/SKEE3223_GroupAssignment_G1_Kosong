################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

-include ../makefile.init

RM := rm -rf

# All of the sources participating in the build are defined here
-include sources.mk
-include Drivers/STM32F1xx_HAL_Driver/Src/subdir.mk
-include Core/Startup/subdir.mk
-include Core/Src/subdir.mk
-include objects.mk

ifneq ($(MAKECMDGOALS),clean)
ifneq ($(strip $(S_DEPS)),)
-include $(S_DEPS)
endif
ifneq ($(strip $(S_UPPER_DEPS)),)
-include $(S_UPPER_DEPS)
endif
ifneq ($(strip $(C_DEPS)),)
-include $(C_DEPS)
endif
endif

-include ../makefile.defs

OPTIONAL_TOOL_DEPS := \
$(wildcard ../makefile.defs) \
$(wildcard ../makefile.init) \
$(wildcard ../makefile.targets) \


BUILD_ARTIFACT_NAME := SKEE3223_GroupAssignment_G1_kosong
BUILD_ARTIFACT_EXTENSION := elf
BUILD_ARTIFACT_PREFIX :=
BUILD_ARTIFACT := $(BUILD_ARTIFACT_PREFIX)$(BUILD_ARTIFACT_NAME)$(if $(BUILD_ARTIFACT_EXTENSION),.$(BUILD_ARTIFACT_EXTENSION),)

# Add inputs and outputs from these tool invocations to the build variables 
EXECUTABLES += \
SKEE3223_GroupAssignment_G1_kosong.elf \

MAP_FILES += \
SKEE3223_GroupAssignment_G1_kosong.map \

SIZE_OUTPUT += \
default.size.stdout \

OBJDUMP_LIST += \
SKEE3223_GroupAssignment_G1_kosong.list \


# All Target
all: main-build

# Main-build Target
main-build: SKEE3223_GroupAssignment_G1_kosong.elf secondary-outputs

# Tool invocations
SKEE3223_GroupAssignment_G1_kosong.elf SKEE3223_GroupAssignment_G1_kosong.map: $(OBJS) $(USER_OBJS) C:\STM32Lim\STM32CudeIDELim\WorkSpaceLim\SKEE3223_GroupAssignment_G1_kosong\STM32F103C8TX_FLASH.ld makefile objects.list $(OPTIONAL_TOOL_DEPS)
	arm-none-eabi-gcc -o "SKEE3223_GroupAssignment_G1_kosong.elf" @"objects.list" $(USER_OBJS) $(LIBS) -mcpu=cortex-m3 -T"C:\STM32Lim\STM32CudeIDELim\WorkSpaceLim\SKEE3223_GroupAssignment_G1_kosong\STM32F103C8TX_FLASH.ld" --specs=nosys.specs -Wl,-Map="SKEE3223_GroupAssignment_G1_kosong.map" -Wl,--gc-sections -static --specs=nano.specs -mfloat-abi=soft -mthumb -Wl,--start-group -lc -lm -Wl,--end-group
	@echo 'Finished building target: $@'
	@echo ' '

default.size.stdout: $(EXECUTABLES) makefile objects.list $(OPTIONAL_TOOL_DEPS)
	arm-none-eabi-size  $(EXECUTABLES)
	@echo 'Finished building: $@'
	@echo ' '

SKEE3223_GroupAssignment_G1_kosong.list: $(EXECUTABLES) makefile objects.list $(OPTIONAL_TOOL_DEPS)
	arm-none-eabi-objdump -h -S $(EXECUTABLES) > "SKEE3223_GroupAssignment_G1_kosong.list"
	@echo 'Finished building: $@'
	@echo ' '

# Other Targets
clean:
	-$(RM) SKEE3223_GroupAssignment_G1_kosong.elf SKEE3223_GroupAssignment_G1_kosong.list SKEE3223_GroupAssignment_G1_kosong.map default.size.stdout
	-@echo ' '

secondary-outputs: $(SIZE_OUTPUT) $(OBJDUMP_LIST)

fail-specified-linker-script-missing:
	@echo 'Error: Cannot find the specified linker script. Check the linker settings in the build configuration.'
	@exit 2

warn-no-linker-script-specified:
	@echo 'Warning: No linker script specified. Check the linker settings in the build configuration.'

.PHONY: all clean dependents main-build fail-specified-linker-script-missing warn-no-linker-script-specified

-include ../makefile.targets
