export const nativeCLoggerLoganInit: (cachePath: string, dirPath: string, maxFile: number, maxDay: number,
  isDebug: boolean, loganUseFakeTime: boolean) => void;

export const nativeCLoggerSaveFileInit: (path: string) => void;

export const nativeCLoggerPrintInit: () => void;

export const nativeCLoggerLoganDestroy: () => void;

export const nativeCLoggerFileDestroy: () => void;

export const nativeSaveFileEnable: (enable: boolean) => void;

export const nativeLoganEnable: (enable: boolean) => void;

export const nativeSavefileLogV: (tag: string, msg: string) => void;

export const nativeSavefileLogD: (tag: string, msg: string) => void;

export const nativeSavefileLogI: (tag: string, msg: string) => void;

export const nativeSavefileLogW: (tag: string, msg: string) => void;

export const nativeSavefileLogE: (tag: string, msg: string) => void;

export const nativeLoganLogV: (tag: string, msg: string) => void;

export const nativeLoganLogD: (tag: string, msg: string) => void;

export const nativeLoganLogI: (tag: string, msg: string) => void;

export const nativeLoganLogW: (tag: string, msg: string) => void;

export const nativeLoganLogE: (tag: string, msg: string) => void;