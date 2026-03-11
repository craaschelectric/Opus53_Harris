EESchema Schematic File Version 2
LIBS:power
LIBS:device
LIBS:switches
LIBS:relays
LIBS:motors
LIBS:transistors
LIBS:conn
LIBS:linear
LIBS:regul
LIBS:74xx
LIBS:cmos4000
LIBS:adc-dac
LIBS:memory
LIBS:xilinx
LIBS:microcontrollers
LIBS:dsp
LIBS:microchip
LIBS:analog_switches
LIBS:motorola
LIBS:texas
LIBS:intel
LIBS:audio
LIBS:interface
LIBS:digital-audio
LIBS:philips
LIBS:display
LIBS:cypress
LIBS:siliconi
LIBS:opto
LIBS:atmel
LIBS:contrib
LIBS:valves
LIBS:VoltageXlate-cache
EELAYER 25 0
EELAYER END
$Descr A4 11693 8268
encoding utf-8
Sheet 2 2
Title ""
Date ""
Rev ""
Comp ""
Comment1 ""
Comment2 ""
Comment3 ""
Comment4 ""
$EndDescr
$Comp
L R_Network08 RN8
U 1 1 5AB08760
P 2950 2900
F 0 "RN8" V 2450 2900 50  0000 C CNN
F 1 "R_Network08" V 3350 2900 50  0000 C CNN
F 2 "Resistors_THT:R_Array_SIP9" V 3425 2900 50  0001 C CNN
F 3 "" H 2950 2900 50  0001 C CNN
	1    2950 2900
	0    -1   -1   0   
$EndComp
$Comp
L Conn_02x08_Odd_Even J5
U 1 1 5AB067DE
P 4250 3600
F 0 "J5" H 4300 4000 50  0000 C CNN
F 1 "Conn_02x08_Odd_Even" H 4300 3100 50  0000 C CNN
F 2 "CLRConnector:ConnSMD2X8_2.54" H 4250 3600 50  0001 C CNN
F 3 "" H 4250 3600 50  0001 C CNN
	1    4250 3600
	0    1    1    0   
$EndComp
$Comp
L Conn_01x16_Female J6
U 1 1 5AB06DA7
P 9500 3300
F 0 "J6" H 9500 4100 50  0000 C CNN
F 1 "Conn_01x16_Female" H 9500 2400 50  0000 C CNN
F 2 "CLRConnector:2.5mmW2BStaggered16pin" H 9500 3300 50  0001 C CNN
F 3 "" H 9500 3300 50  0001 C CNN
	1    9500 3300
	1    0    0    -1  
$EndComp
Wire Wire Line
	4550 2600 4550 3400
Wire Wire Line
	4450 2700 4450 3400
Wire Wire Line
	4350 2800 4350 3400
Wire Wire Line
	4250 2900 4250 3400
Wire Wire Line
	4150 3000 4150 3400
Wire Wire Line
	4050 3100 4050 3400
Wire Wire Line
	3950 3200 3950 3400
Wire Wire Line
	3850 3300 3850 3400
Wire Wire Line
	3850 3900 3850 4000
Wire Wire Line
	3950 3900 3950 4200
Wire Wire Line
	4050 3900 4050 4300
Wire Wire Line
	4150 3900 4150 4400
Wire Wire Line
	4250 3900 4250 4500
Wire Wire Line
	4350 3900 4350 4650
Wire Wire Line
	4450 3900 4450 4750
Wire Wire Line
	4550 4850 4550 3900
Connection ~ 3850 3300
Connection ~ 3950 3200
Connection ~ 4050 3100
Connection ~ 4150 3000
Connection ~ 4250 2900
Connection ~ 4350 2800
Connection ~ 4450 2700
Connection ~ 4550 2600
$Comp
L R_Network08 RN7
U 1 1 5AB07E47
P 2900 4400
F 0 "RN7" V 2400 4400 50  0000 C CNN
F 1 "R_Network08" V 3300 4400 50  0000 C CNN
F 2 "Resistors_THT:R_Array_SIP9" V 3375 4400 50  0001 C CNN
F 3 "" H 2900 4400 50  0001 C CNN
	1    2900 4400
	0    -1   1    0   
$EndComp
Connection ~ 3850 4000
Wire Wire Line
	3800 4200 3800 4100
Wire Wire Line
	3800 4100 3100 4100
Connection ~ 3950 4200
Wire Wire Line
	3700 4300 3700 4200
Wire Wire Line
	3700 4200 3100 4200
Connection ~ 4050 4300
Wire Wire Line
	3650 4400 3650 4300
Wire Wire Line
	3650 4300 3100 4300
Connection ~ 4150 4400
Wire Wire Line
	3600 4500 3600 4400
Wire Wire Line
	3600 4400 3100 4400
Connection ~ 4250 4500
Wire Wire Line
	3550 4650 3550 4500
Wire Wire Line
	3550 4500 3100 4500
Connection ~ 4350 4650
Wire Wire Line
	3500 4750 3500 4600
Wire Wire Line
	3500 4600 3100 4600
Connection ~ 4450 4750
Wire Wire Line
	3450 4850 3450 4700
Wire Wire Line
	3450 4700 3100 4700
Connection ~ 4550 4850
Wire Wire Line
	2750 3300 2450 3300
Wire Wire Line
	2450 3300 2450 5100
Wire Wire Line
	2450 4700 2700 4700
Connection ~ 2450 4700
$Comp
L Conn_01x01 J4
U 1 1 5AB08768
P 2450 5300
F 0 "J4" H 2450 5400 50  0000 C CNN
F 1 "Conn_01x01" H 2450 5200 50  0000 C CNN
F 2 "Connectors:1pin" H 2450 5300 50  0001 C CNN
F 3 "" H 2450 5300 50  0001 C CNN
	1    2450 5300
	0    1    1    0   
$EndComp
Wire Wire Line
	3450 4850 7350 4850
Wire Wire Line
	3500 4750 7350 4750
Wire Wire Line
	3550 4650 7350 4650
Wire Wire Line
	3600 4500 6450 4500
Wire Wire Line
	3650 4400 6550 4400
Wire Wire Line
	3700 4300 6700 4300
Wire Wire Line
	3800 4200 6800 4200
Wire Wire Line
	3100 4000 6900 4000
Wire Wire Line
	3150 3300 7350 3300
Wire Wire Line
	3150 3200 7350 3200
Wire Wire Line
	3150 3100 7350 3100
Wire Wire Line
	3150 3000 7350 3000
Wire Wire Line
	3150 2900 7350 2900
Wire Wire Line
	3150 2800 7350 2800
Wire Wire Line
	3150 2700 7350 2700
Wire Wire Line
	3150 2600 7350 2600
$Comp
L R_Pack08 RN5
U 1 1 5AB0AD43
P 7550 2900
F 0 "RN5" V 7050 2900 50  0000 C CNN
F 1 "R_Pack08" V 7950 2900 50  0000 C CNN
F 2 "Housings_DIP:DIP-16_W7.62mm" V 8025 2900 50  0001 C CNN
F 3 "" H 7550 2900 50  0001 C CNN
	1    7550 2900
	0    1    -1   0   
$EndComp
$Comp
L R_Pack08 RN6
U 1 1 5AB0AE34
P 7550 4550
F 0 "RN6" V 7050 4550 50  0000 C CNN
F 1 "R_Pack08" V 7950 4550 50  0000 C CNN
F 2 "Housings_DIP:DIP-16_W7.62mm" V 8025 4550 50  0001 C CNN
F 3 "" H 7550 4550 50  0001 C CNN
	1    7550 4550
	0    1    1    0   
$EndComp
Wire Wire Line
	7750 2600 9300 2600
Wire Wire Line
	7750 2700 9300 2700
Wire Wire Line
	9300 2800 7750 2800
Wire Wire Line
	9300 2900 7750 2900
Wire Wire Line
	7750 3000 9300 3000
Wire Wire Line
	7750 3100 9300 3100
Wire Wire Line
	9300 3200 7750 3200
Wire Wire Line
	9300 3300 7750 3300
Wire Wire Line
	9300 3400 8400 3400
Wire Wire Line
	8400 3400 8400 4850
Wire Wire Line
	8400 4850 7750 4850
Wire Wire Line
	9300 3500 8450 3500
Wire Wire Line
	8450 3500 8450 4750
Wire Wire Line
	8450 4750 7750 4750
Wire Wire Line
	9300 3600 8500 3600
Wire Wire Line
	8500 3600 8500 4650
Wire Wire Line
	8500 4650 7750 4650
Wire Wire Line
	9300 3700 8550 3700
Wire Wire Line
	8550 3700 8550 4550
Wire Wire Line
	8550 4550 7750 4550
Wire Wire Line
	9300 3800 8600 3800
Wire Wire Line
	8600 3800 8600 4450
Wire Wire Line
	8600 4450 7750 4450
Wire Wire Line
	9300 3900 8650 3900
Wire Wire Line
	8650 3900 8650 4350
Wire Wire Line
	8650 4350 7750 4350
Wire Wire Line
	9300 4000 8700 4000
Wire Wire Line
	8700 4000 8700 4250
Wire Wire Line
	8700 4250 7750 4250
Wire Wire Line
	9300 4100 8750 4100
Wire Wire Line
	8750 4100 8750 4150
Wire Wire Line
	8750 4150 7750 4150
Wire Wire Line
	6450 4500 6450 4550
Wire Wire Line
	6450 4550 7350 4550
Wire Wire Line
	6550 4400 6550 4450
Wire Wire Line
	6550 4450 7350 4450
Wire Wire Line
	6700 4300 6700 4350
Wire Wire Line
	6700 4350 7350 4350
Wire Wire Line
	6800 4200 6800 4250
Wire Wire Line
	6800 4250 7350 4250
Wire Wire Line
	6900 4000 6900 4150
Wire Wire Line
	6900 4150 7350 4150
Wire Wire Line
	2700 4000 2450 4000
Connection ~ 2450 4000
$EndSCHEMATC
