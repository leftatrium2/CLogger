import { ICLogger, T } from 'snlogger/ets/base/ILog'
import { CLoggerLevel } from '../util/CLoggerLevel'
import { CLoggerPlatformUtil } from "../util/CLoggerPlatformUtil"
import {
  nativeLoganLogV,
  nativeLoganLogD,
  nativeLoganLogI,
  nativeLoganLogW,
  nativeLoganLogE
} from "libsnlogger.so"

export class LoganLogImpl implements ICLogger {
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
        nativeLoganLogV(tag?.tag(), content)
        break
      case CLoggerLevel.d:
        nativeLoganLogD(tag?.tag(), content)
        break
      case CLoggerLevel.i:
        nativeLoganLogI(tag?.tag(), content)
        break
      case CLoggerLevel.w:
        nativeLoganLogW(tag?.tag(), content)
        break
      case CLoggerLevel.e:
      case CLoggerLevel.wtf:
      case CLoggerLevel.crash:
        nativeLoganLogE(tag?.tag(), content)
        break
    }
  }
}