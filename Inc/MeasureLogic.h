/*
 * MeasureLogic.h
 *
 *  Created on: Jul 5, 2023
 *      Author: Huawei
 */



#ifndef INC_MEASURELOGIC_H_
#define INC_MEASURELOGIC_H_

//#include "chart.h"

#define CALC_SIGNAL_DC_START (4000)
#define CALC_SIGNAL_DC_LEN (1000)
#define CALC_SIGNAL_DC_GAIN_mV (0)

#define PROBE_CONNECTION_CHECK_START (500)
#define PROBE_CONNECTION_CHECK_LEN (2000)
#define PROBE_CONNECTION_CHECK_THRESHOLD (1500)
#define PROBE_CONNECTION_CHECK_GAIN_mV (0)
#define PROBE_CONNECTION_CHECK_ZOND (5)

// 01.04.2025 start 620 (Булатов А.С)
//#define DELAY_LINE_LENGTH_CALC_START (620)
// 14.04.2026 start 400 (Булатов А.С)
#define DELAY_LINE_LENGTH_CALC_START (400)
#define DELAY_LINE_LENGTH_CALC_LEN (2000)
#define DELAY_LINE_LENGTH_GAIN_mV (700)

#define COUPLING_CHECK_SPREAD_CALC_START (500)
#define COUPLING_CHECK_SPREAD_CALC_LEN (6000)

#define COUPLING_CHECK_ZONES (3)
#define COUPLING_CHECK_ZONE_STARTS {300, 800, 1300}
#define COUPLING_CHECK_ZONE_LENS {500, 500, 500}


#define ACF_PEAKS_FINDER_START (200)
#define ACF_PEAKS_FINDER_LEN (100)
#define ACF_PEAKS_FINDER_NUM (30)


#define GAIN_ADJUST_LEN (6000)
// 0.0 V
#define GAIN_ADJUST_MIN_GAIN (1)
// 1.3 V
#define GAIN_ADJUST_MAX_GAIN (105)
#define GAIN_ADJUST_MIN_SIGNAL_VAL (200)
#define GAIN_ADJUST_MAX_SIGNAL_VAL (4000)
#define GAIN_ADJUST_TO_INC_VAL (3600)

#define ACQUIRE_PROBE_PARAMS_MIN_PEAK_POS (4)
#define ACQUIRE_PROBE_PARAMS_MAX_PEAK_POS (16)

#define PE_ZERO_BUFLEN (6)

typedef enum
{
	ProbeA5 = 0,
	ProbeB5 = 1,
	ProbeA10 = 2,
	ProbeB10 = 3,
	ProbeUnknown = 100
} tProbeType;

typedef enum
{
	EE = 0,
	PE = 1
} tMeasureMethod;

typedef struct
{
  float x; // код
  float y; // мера
} tLUT_point;

typedef struct
{
	float Velocity;		// скорость УЗ (5920 м/с)
	tLUT_point GradLUT[20];	// градуировочная таблица
	uint8_t GradLUT_Size;	// фактическая длина град. таблицы (2..20)

	uint8_t dummy_pad;		// пустышка (прокладка)

	uint8_t DAC_GainCurve[1108];	// кривая усиления (DAC1)
	uint16_t Dpos;	// позиция сигнала D для TIM2 CH1
	uint16_t Threshold;	// порог для компаратора (DAC2)

	uint16_t ZeroLeftBound;	// левая граница (начало поиска нуля)
	uint8_t ZeroGainDAC1;	// статическое усиление (DAC1)
	uint8_t ZeroZondWidth;	// ширина зонда

	uint16_t dummy_pad2;	// пустышка 2 байта

	float ZeroGradPos;		// значение нуля PE при градуировке
	uint16_t ZeroThreshold;	// значение порога для нуля PE

	uint16_t ThresholdTable[9]; // пороги для "усилений" max +4 +3 +2 +1 norm -1 -2 min
} tPE_Settings;


extern tProbeType ProbeType; // тип подключенного датчика

extern uint8_t IsProbeConnected; // датчик подключен
extern uint8_t IsCoupled; // есть АК
extern uint8_t IsDelayLinePresence; // есть ЛЗ
extern uint8_t IsProbeParamsObtained; // параметры датчика измерены и вычислены
extern uint8_t IsProbeParamsObtainedPrevState;
extern uint8_t IsGainAdjusting; // в процессе автоподстройки усиления
extern uint8_t IsReadyToMeasure; // датчик подключен, параметры собраны, усиление нуля подстроено, готов измерять
extern uint8_t ProbeStateFlowReset; // флаг сброса машины состояний (1 - сброс)

extern int16_t SignalDC; // средняя точка сигнала (смещение)
extern uint32_t LeftBound; // левая граница для EE
extern uint32_t DelayLineLen; // длина ЛЗ
extern tMeasureMethod MeasureMethod; // 0 - ADC (EE), 1 - TIM2 (PE)

extern tPE_Settings PE_Settings; // настройки PE

extern uint32_t PE_ZeroFiltered; // красный ноль (обновляется при отсутствии АК), equ 200 MHz
extern uint32_t PE_ZeroCurrent; // красный ноль (обновляется при отсутствии АК) 100 MHz
extern int32_t PE_BlueZero; // синий ноль при подключении датчика, 100 MHz
extern int32_t PE_RedZero; // красный ноль при подключении датчика, 100 MHz
extern float TrueZeroFiltered; // 200 MHz

extern uint8_t PE_ZeroFilterReset; // флаг сброса фильтра (1 - сброс)

void ProbeStateFlow( uint16_t* Signal); // машина состояний

uint32_t Do( uint8_t act, uint32_t p1, uint32_t p2, uint32_t p3);

#endif /* INC_MEASURELOGIC_H_ */
