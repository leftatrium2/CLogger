import { ICLogger, T } from "../base/ILog"
import { CLoggerLevel } from "../util/CLoggerLevel"
import { hilog } from '@kit.PerformanceAnalysisKit';
import { CLoggerUtils } from "../util/CLoggerUtils"

export class PrintLogImpl implements ICLogger {
  private isEnable: boolean = false

  enable() {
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
    let errorMsg = error ? error.message : "none"
    switch (logLevel) {
      case CLoggerLevel.v:
        hilog.debug(0x0000, CLoggerUtils.parseTAG(tag), `error:${errorMsg} message:${message}`)
        break
      case CLoggerLevel.d:
        hilog.debug(0x0000, CLoggerUtils.parseTAG(tag), `error:${errorMsg} message:${message}`)
        break
      case CLoggerLevel.i:
        hilog.info(0x0000, CLoggerUtils.parseTAG(tag), `error:${errorMsg} message:${message}`)
        break
      case CLoggerLevel.w:
        hilog.warn(0x0000, CLoggerUtils.parseTAG(tag), `error:${errorMsg} message:${message}`)
        break
      case CLoggerLevel.e:
        hilog.error(0x0000, CLoggerUtils.parseTAG(tag), `error:${errorMsg} message:${message}`)
        break
    }
  }
}