#!/bin/bash
# POD-100 构建脚本 (SC95F8673X, C51 命令行)
# ⚠️ 逐文件编译 — for循环括号与C51 OPTIMIZE()/INCDIR()冲突

C51="/f/keil/C51/BIN/C51.EXE"
A51="/f/keil/C51/BIN/A51.EXE"
LX51="/f/keil/C51/BIN/LX51.EXE"
OHX51="/f/keil/C51/BIN/OHX51.EXE"

INCDIR="sdk;01_HAL;02_Driver;02_Driver/wifi;03_Service;04_App;04_App/smc;."
DEFINE="SC95F8x7x"
OUTDIR="Output"

echo "=== POD-100 Build ==="
mkdir -p $OUTDIR

cc() {
    local src="$1"
    local base
    base=$(basename "$src" .c)
    base=$(basename "$base" .C)
    echo "  C51: $src"
    local out
    out=$("$C51" "$src" LARGE OMF2 "OPTIMIZE(6,SPEED)" "INCDIR($INCDIR)" "DEFINE($DEFINE)" "OBJECT($OUTDIR/$base.obj)" 2>&1)
    local ret=$?
    echo "$out"
    # C51 returns non-zero for warnings too; check output for actual errors
    if echo "$out" | grep -q "ERROR(S)"; then
        if ! echo "$out" | grep -q "0 ERROR(S)"; then
            echo "ERROR: $src (compiler errors)"; exit 1
        fi
    elif [ $ret -ne 0 ]; then
        # No error count line but non-zero exit
        echo "WARNING: $src (exit=$ret, no errors detected)"
    fi
}

# 第1轮: 01_HAL
echo "--- Round 1: 01_HAL ---"
cc "01_HAL/sc95f_gpio.c"
cc "01_HAL/sc95f_timer0.c"
cc "01_HAL/sc95f_timer1.c"
cc "01_HAL/sc95f_timer2.c"
cc "01_HAL/sc95f_timer3.c"
cc "01_HAL/sc95f_timer4.c"
cc "01_HAL/sc95f_adc.c"
cc "01_HAL/sc95f_btm.c"
cc "01_HAL/sc95f_pwm.c"
cc "01_HAL/sc95f_int.c"
cc "01_HAL/sc95f_uart0.c"
cc "01_HAL/sc95f_usci0.c"
cc "01_HAL/sc95f_usci1.c"
cc "01_HAL/sc95f_usci2.c"
cc "01_HAL/sc95f_usci3.c"
cc "01_HAL/sc95f_usci4.c"
cc "01_HAL/sc95f_usci5.c"
cc "01_HAL/sc95f_crc.c"
cc "01_HAL/sc95f_iap.c"
cc "01_HAL/sc95f_option.c"
cc "01_HAL/sc95f_wdt.c"
cc "01_HAL/sc95f_pwr.c"
cc "01_HAL/sc95f_ddic.c"
cc "01_HAL/sc95f_mdu.c"
cc "01_HAL/sc95f_acmp.c"
cc "01_HAL/putchar.c"
cc "01_HAL/SC_Init.c"
cc "01_HAL/SC_it.c"
cc "01_HAL/SysFunVarDefine.c"
cc "01_HAL/CompCtrlDefine.c"
cc "01_HAL/CallBackFunction.c"

# 第2轮: 02_Driver
echo "--- Round 2: 02_Driver ---"
cc "02_Driver/drv_buzzer.c"
cc "02_Driver/drv_tm1668.c"
cc "02_Driver/drv_touch.c"
cc "02_Driver/drv_ntc.c"
cc "02_Driver/drv_water.c"
cc "02_Driver/drv_tank.c"
cc "02_Driver/drv_fan.c"
cc "02_Driver/drv_comp.c"
cc "02_Driver/drv_humidity.c"
cc "02_Driver/TKDriver.C"
cc "02_Driver/wifi/mcu_uart_adapt.c"
cc "02_Driver/wifi/cloud_system.c"
cc "02_Driver/wifi/cloud_protocol.c"
cc "02_Driver/wifi/system_api.c"

# 第3轮: 03_Service
echo "--- Round 3: 03_Service ---"
cc "03_Service/srv_eeprom.c"

# 第4轮: 04_App
echo "--- Round 4: 04_App ---"
cc "04_App/main.c"
cc "04_App/app_scheduler.c"
cc "04_App/smc/smc_powerup.c"
cc "04_App/smc/smc_standby.c"
cc "04_App/smc/smc_power.c"
cc "04_App/smc/smc_mode.c"
cc "04_App/smc/smc_constwet.c"
cc "04_App/smc/smc_lock.c"
cc "04_App/smc/smc_timer.c"
cc "04_App/smc/smc_sensor.c"
cc "04_App/smc/smc_display.c"
cc "04_App/smc/smc_fault.c"
cc "04_App/smc/smc_buzzer.c"
cc "04_App/smc/smc_wifi.c"
cc "04_App/smc/smc_selftest.c"
cc "04_App/smc/smc_defrost.c"
cc "04_App/smc/smc_engineer.c"
cc "04_App/smc/smc_arbitrate.c"

# 第5轮: 根目录 g_sys.c
echo "--- Round 5: g_sys.c ---"
cc "g_sys.c"

# A51 STARTUP
echo "--- Round 6: STARTUP.A51 ---"
out=$("$A51" "sdk/STARTUP.A51" "OBJECT($OUTDIR/STARTUP.obj)" 2>&1)
echo "$out"
# Check for actual errors (not "0 ERROR(S)" success message)
if echo "$out" | grep -qE "^\\*\\*\\* ERROR|FATAL|syntax error|undefined identifier|cannot open"; then echo "ERROR: STARTUP.A51"; exit 1; fi

# 链接
echo "--- Round 7: LX51 Link ---"
cd $OUTDIR || exit 1
OBJS=""
for f in *.obj; do
    if [ "$OBJS" = "" ]; then OBJS="$f"
    else OBJS="$OBJS, $f"
    fi
done
LIBS="../sdk/SC95F8X7X_HighSensitive_lib_T1_L_V2.2.0.LIB, ../sdk/SC95FXX7X_IAP_L_lib_V1.4.0.LIB, ../sdk/SC95FXX7X_CRC_L_lib_V1.0.0.LIB"
echo "$OBJS, $LIBS TO FIRMWARE_POD100" > lx.txt
out=$("$LX51" "@lx.txt" 2>&1)
echo "$out"
# Check for actual errors (not "0 ERROR(S)" success message)
if echo "$out" | grep -qE "^\\*\\*\\* ERROR|FATAL|syntax error|undefined identifier|cannot open"; then cd ..; echo "ERROR: LX51 link"; exit 1; fi
cd ..

# OHX51 → HEX
echo "--- Round 8: OHX51 ---"
cd $OUTDIR
out=$("$OHX51" "FIRMWARE_POD100" 2>&1)
echo "$out"
# Check for actual errors (not "0 ERROR(S)" success message)
if echo "$out" | grep -qE "^\\*\\*\\* ERROR|FATAL|syntax error|undefined identifier|cannot open"; then cd ..; echo "ERROR: OHX51"; exit 1; fi
cd ..

echo ""
echo "=== BUILD SUCCESS ==="
ls -la Output/FIRMWARE_POD100*
