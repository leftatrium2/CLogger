import { ICLogger, T } from '../base/ILog'
import { CLoggerLevel } from '../util/CLoggerLevel'
import {
  nativeSavefileLogD,
  nativeSavefileLogE,
  nativeSavefileLogI,
  nativeSavefileLogV,
  nativeSavefileLogW
} from "libsnlogger.so"
import { CLoggerPlatformUtil } from "../util/CLoggerPlatformUtil"

export class SaveFileLogImpl implements ICLogger {
  private isEnable: boolean = false

  enable(): boolean {
    return this.isEnable
  }

  setEnable(isEnable: boolean) {
    this.isEnable = isEnable
  }

  onLog(
    logLevel: CLoggerLevel,
    tag?: T,
    message?: string,
    error?: Error
  ) {
    let content = CLoggerPlatformUtil.parse(message ? message : "", error ? error : new Error())
    switch (logLevel) {
      case CLoggerLevel.v:
        nativeSavefileLogV(tag?.tag(), content)
        break
      case CLoggerLevel.d:
        nativeSavefileLogD(tag?.tag(), content)
        break
      case CLoggerLevel.i:
        nativeSavefileLogI(tag?.tag(), content)
        break
      case CLoggerLevel.w:
        nativeSavefileLogW(tag?.tag(), content)
        break
      case CLoggerLevel.e:
      case CLoggerLevel.wtf:
      case CLoggerLevel.crash:
        nativeSavefileLogE(tag?.tag(), content)
        break
    }
  }
}