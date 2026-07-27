#ifndef EMG_PROCESSOR_H
#define EMG_PROCESSOR_H

#include <stdint.h>

class EMGProcessor {
public:
    EMGProcessor(int emgPin, int detectPin);
    void process();
    int getRaw();
    float getFiltered();
    int getEnvelope();
    int getDetect();

private:
    int _emgPin;
    int _detectPin;

    static const int BUFFER_SIZE = 32;
    int _circularBuffer[BUFFER_SIZE];
    int _dataIndex;
    int _bufferSum;

    float _z1[4];
    float _z2[4];

    int sEmgRawValue;
    float sEmgfilteredValue;
    int sEmgEnvelopeValue;
    int isWear;

    float butterworthFilter(float input);
    int calculateEnvelope(int abs_emg);
};

#endif