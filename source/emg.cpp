#include "pxt.h"
#include "MicroBit.h"
#include "emg.h"

// 构造函数
EMGProcessor::EMGProcessor(int emgPin, int detectPin)
    : _emgPin(emgPin),
      _detectPin(detectPin),
      _dataIndex(0),
      _bufferSum(0) {
    for (int i = 0; i < BUFFER_SIZE; i++) _circularBuffer[i] = 0;
    for (int i = 0; i < 4; i++) { _z1[i] = 0.0f; _z2[i] = 0.0f; }
    sEmgRawValue = 0;
    sEmgfilteredValue = 0.0f;
    sEmgEnvelopeValue = 0;
    isWear = 0;
}

// 一次完整处理
void EMGProcessor::process() {
    // 读取模拟引脚（micro:bit 的 ADC 为 10 位，值 0~1023）
    auto emgPinObj = uBit.io.getPin(_emgPin);
    if (emgPinObj) {
        sEmgRawValue = emgPinObj->getAnalogValue();
    }

    // 读取数字检测引脚
    auto detectPinObj = uBit.io.getPin(_detectPin);
    if (detectPinObj) {
        isWear = detectPinObj->getDigitalValue();
    }

    // 滤波和包络计算
    sEmgfilteredValue = butterworthFilter(sEmgRawValue);
    sEmgEnvelopeValue = calculateEnvelope(abs(sEmgfilteredValue));
}

// 巴特沃斯带通滤波器（完全复制原库）
float EMGProcessor::butterworthFilter(float input) {
    float output = input;
    {
        float x = output - (-0.55195385f * _z1[0]) - (0.60461714f * _z2[0]);
        output = 0.00223489f * x + (0.00446978f * _z1[0]) + (0.00223489f * _z2[0]);
        _z2[0] = _z1[0];
        _z1[0] = x;
    }
    {
        float x = output - (-0.86036562f * _z1[1]) - (0.63511954f * _z2[1]);
        output = 1.00000000f * x + (2.00000000f * _z1[1]) + (1.00000000f * _z2[1]);
        _z2[1] = _z1[1];
        _z1[1] = x;
    }
    {
        float x = output - (-0.37367240f * _z1[2]) - (0.81248708f * _z2[2]);
        output = 1.00000000f * x + (-2.00000000f * _z1[2]) + (1.00000000f * _z2[2]);
        _z2[2] = _z1[2];
        _z1[2] = x;
    }
    {
        float x = output - (-1.15601175f * _z1[3]) - (0.84761589f * _z2[3]);
        output = 1.00000000f * x + (-2.00000000f * _z1[3]) + (1.00000000f * _z2[3]);
        _z2[3] = _z1[3];
        _z1[3] = x;
    }
    return output;
}

// 包络计算（滑动平均后放大2倍）
int EMGProcessor::calculateEnvelope(int abs_emg) {
    _bufferSum -= _circularBuffer[_dataIndex];
    _bufferSum += abs_emg;
    _circularBuffer[_dataIndex] = abs_emg;
    _dataIndex = (_dataIndex + 1) % BUFFER_SIZE;
    return (_bufferSum / BUFFER_SIZE) * 2;
}

// 获取各信号
int EMGProcessor::getRaw() { return sEmgRawValue; }
float EMGProcessor::getFiltered() { return sEmgfilteredValue; }
int EMGProcessor::getEnvelope() { return sEmgEnvelopeValue; }
int EMGProcessor::getDetect() { return isWear; }

// ---------- 导出给 TypeScript 调用的 C 函数 ----------
extern "C" {
    PXT_EXPORT void* emg_create(int emgPin, int detectPin) {
        return new EMGProcessor(emgPin, detectPin);
    }

    PXT_EXPORT void emg_process(void* proc) {
        ((EMGProcessor*)proc)->process();
    }

    PXT_EXPORT int emg_getRaw(void* proc) {
        return ((EMGProcessor*)proc)->getRaw();
    }

    PXT_EXPORT float emg_getFiltered(void* proc) {
        return ((EMGProcessor*)proc)->getFiltered();
    }

    PXT_EXPORT int emg_getEnvelope(void* proc) {
        return ((EMGProcessor*)proc)->getEnvelope();
    }

    PXT_EXPORT int emg_getDetect(void* proc) {
        return ((EMGProcessor*)proc)->getDetect();
    }
}