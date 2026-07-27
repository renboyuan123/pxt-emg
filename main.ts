//% weight=100 color=#0fbc11 icon="💪"
namespace EMG {
    // 创建一个 EMG 处理器实例
    //% blockId=emg_create block="create EMG processor on pin %emgPin|detect pin %detectPin"
    //% emgPin.fieldEditor="gridpicker" emgPin.fieldOptions.columns=4
    //% detectPin.fieldEditor="gridpicker" detectPin.fieldOptions.columns=4
    //% shim=emg_create
    export function create(emgPin: DigitalPin, detectPin: DigitalPin): EMGProcessor {
        // 实际由 C++ 实现
        return undefined;
    }
}

// 封装 C++ 对象的类
//% block="EMG Processor"
class EMGProcessor {
    private _ptr: number;  // 存储 C++ 对象指针

    // 构造函数（不直接暴露积木）
    constructor(ptr: number) {
        this._ptr = ptr;
    }

    // 处理一次采样（读取引脚并滤波）
    //% blockId=emg_process block="process %processor"
    //% shim=emg_process
    public process(): void {
        // C++ 实现
    }

    // 获取原始 ADC 值 (0~1023)
    //% blockId=emg_getRaw block="raw value of %processor"
    //% shim=emg_getRaw
    public getRaw(): number {
        return 0;
    }

    // 获取滤波后的值（浮点数）
    //% blockId=emg_getFiltered block="filtered value of %processor"
    //% shim=emg_getFiltered
    public getFiltered(): number {
        return 0;
    }

    // 获取包络信号（整型，用于肌肉活动强度）
    //% blockId=emg_getEnvelope block="envelope value of %processor"
    //% shim=emg_getEnvelope
    public getEnvelope(): number {
        return 0;
    }

    // 获取佩戴检测（0=未佩戴，1=佩戴）
    //% blockId=emg_getDetect block="detect state of %processor"
    //% shim=emg_getDetect
    public getDetect(): number {
        return 0;
    }
}

// 声明所有 C++ 函数（shim 链接）
declare function emg_create(emgPin: number, detectPin: number): number;
declare function emg_process(ptr: number): void;
declare function emg_getRaw(ptr: number): number;
declare function emg_getFiltered(ptr: number): number;
declare function emg_getEnvelope(ptr: number): number;
declare function emg_getDetect(ptr: number): number;