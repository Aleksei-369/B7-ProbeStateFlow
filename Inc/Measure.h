/*
 * Measure.h
 *
 *  Created on: 9 дек. 2021 г.
 *      Author: User
 */

#ifndef INC_MEASURE_H_
#define INC_MEASURE_H_

#include "stm32h7xx_hal.h"
#include "GPIO.h"

#define DMA_TRANSACTION_QTY  (1108)

typedef struct
{
 uint8_t* DAC1_CH1_mem; // здесь живет кривая усиления (ВРЧ). Размер DMA_TRANSACTION_QTY
 uint16_t* ADC_mem; // это буфер АЦП. Размер 3 * DMA_TRANSACTION_QTY
 int16_t* Signal_mem; // здесь живет сигнал собранный с 3х АЦП. Размер 18 * DMA_TRANSACTION_QTY
} tMesureMemInstance;

extern DMA_HandleTypeDef hdma_adc1;
extern DMA_HandleTypeDef hdma_adc2;
extern DMA_HandleTypeDef hdma_adc3;
extern DMA_HandleTypeDef hdma_dac1_ch1;
extern DMA_HandleTypeDef hdma_tim2_ch4;

extern TIM_HandleTypeDef htim4;

extern uint16_t DAC1_ch2; // порог для внешнего компаратора
extern uint8_t ZondB_Width; // ширина зонда
extern uint8_t ZondType; // тип зонда (однополярный/двуполярный)
extern uint8_t SingleDual; // 0 - Single, 1 - Dual (к какому каналу подключен приемник)
extern uint8_t GeneratorChannel; // к каому каналу подключен генератор (0 - первый, 1 - второй)
extern uint8_t ReadyToCalc; // Замер выполнен, есть АК, усиление подстроено (для EE) => можно вычислять результат
extern uint32_t D_FallingEdgePos; // TIM2CH1 output compare
extern uint32_t TIM2CH4Ticks[6]; // временные метки компаратора

extern void ExtAnalogPeripheral( uint8_t NewState);
extern void MeasureInit( void ( *pErrorHandle)(), tMesureMemInstance S);
extern void Measure();
extern void Measure_PE();
extern void SetSingleDual( uint8_t NewState);
extern void SetGeneratorChannel( uint8_t ChannelNum);
extern void DAC1_BufFill( uint32_t U_mV);
extern void StaticGainBufFill( uint8_t code);
extern void GainCurveBuffFill( uint8_t* src);
extern void Timer4_IRQ();

#endif /* INC_MEASURE_H_ */
