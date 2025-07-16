import { ICLogger, T } from 'snlogger/ets/base/ILog'
import { CLoggerConfig } from 'snlogger/ets/config/CLoggerConfig'
import { PrintLogImpl } from 'snlogger/ets/impl/PrintLogImpl'
import { SaveFileLogImpl } from 'snlogger/ets/impl/SaveFileLogImpl'
import { LoganLogImpl } from 'snlogger/ets/impl/LoganLogImpl'
import { CLoggerLevel } from './util/CLoggerLevel'
import { nativeCLoggerLoganInit, nativeCLoggerSaveFileInit, nativeCLoggerPrintInit } from "libsnlogger.so"
import { nativeCLoggerLoganDestroy, nativeCLoggerFileDestroy } from "libsnlogger.so"

const CLOGGER_PRINTABLE_KEY = "CLOGGER_PRINTABLE"
const CLOGGER_SAVEFILE_KEY = "CLOGGER_SAVEFILE"
const CLOGGER_LOGAN_KEY = "CLOGGER_LOGAN"

export interface LogExecute {
  execute(log: ICLogger, tag?: T, content?: string, error?: Error): void
}

export class CLoggerSDKT implements T {
  tag(): string {
    return "CODE";
  }
}

class LogExecuteD implements LogExecute {
  execute(log: ICLogger, tag: T, content: string, error: Error): void {
    log.onLog(CLoggerLevel.d, tag, content, error)
  }
}

class LogExecuteI implements LogExecute {
  execute(log: ICLogger, tag: T, content: string, error: Error): void {
    log.onLog(CLoggerLevel.i, tag, content, error)
  }
}

class LogExecuteV implements LogExecute {
  execute(log: ICLogger, tag: T, content: string, error: Error): void {
    log.onLog(CLoggerLevel.v, tag, content, error)
  }
}

class LogExecuteW implements LogExecute {
  execute(log: ICLogger, tag: T, content: string, error: Error): void {
    log.onLog(CLoggerLevel.w, tag, content, error)
  }
}

class LogExecuteE implements LogExecute {
  execute(log: ICLogger, tag: T, content: string, error: Error): void {
    log.onLog(CLoggerLevel.e, tag, content, error)
  }
}

class LogExecuteCrash implements LogExecute {
  execute(log: ICLogger, tag: T, content: string, error: Error): void {
    log.onLog(CLoggerLevel.crash, tag, content, error)
  }
}

class LogExecuteWtf implements LogExecute {
  execute(log: ICLogger, tag: T, content: string, error: Error): void {
    log.onLog(CLoggerLevel.wtf, tag, content, error)
  }
}

export class CLogger {
  isLogan: boolean = false
  isSaveFile: boolean = false
  isPrintable: boolean = true
  private static instance: CLogger
  private sLogList: Map<string, ICLogger> = new Map()
  private loggerConfig?: CLoggerConfig
  private printLogImpl: PrintLogImpl = new PrintLogImpl()
  private saveFileLogImpl: SaveFileLogImpl = new SaveFileLogImpl()
  private loganLogImpl: LoganLogImpl = new LoganLogImpl()
  private logExecuteD: LogExecuteD = new LogExecuteD()
  private logExecuteI: LogExecuteI = new LogExecuteI()
  private logExecuteV: LogExecuteV = new LogExecuteV()
  private logExecuteW: LogExecuteW = new LogExecuteW()
  private logExecuteE: LogExecuteE = new LogExecuteE()
  private logExecuteCrash: LogExecuteCrash = new LogExecuteCrash()
  private logExecuteWtf: LogExecuteWtf = new LogExecuteCrash()

  private constructor() {
    // constructor is not allow to call from outside
  }

  static getInstance() {
    if (!CLogger.instance) {
      CLogger.instance = new CLogger()
    }
    return CLogger.instance
  }

  private initPrintable(config: CLoggerConfig) {
    this.isPrintable = config.printable
    this.printLogImpl.setEnable(config.printable)
    if (config.printable) {
      this.addLogImpl(CLOGGER_PRINTABLE_KEY, this.printLogImpl)
      nativeCLoggerPrintInit()
    }
  }

  private initSaveDisk(config: CLoggerConfig) {
    this.isSaveFile = config.saveToDisk
    this.saveFileLogImpl.setEnable(config.saveToDisk)
    if (config.saveToDisk) {
      this.addLogImpl(CLOGGER_SAVEFILE_KEY, this.saveFileLogImpl)
      nativeCLoggerSaveFileInit(config.saveToDiskLog)
    }
  }

  private initLogan(config: CLoggerConfig) {
    this.isLogan = config.logan
    this.saveFileLogImpl.setEnable(config.logan)
    if (config.logan) {
      this.addLogImpl(CLOGGER_LOGAN_KEY, this.loganLogImpl)
      nativeCLoggerLoganInit(config.loganCache, config.loganDir, config.loganMaxFile, config.loganMaxDay,
        config.loganIsDebug, config.loganUseFakeTime)
    }
  }

  initWithConfig(config: CLoggerConfig) {
    this.loggerConfig = config
    this.initPrintable(config)
    this.initSaveDisk(config)
    this.initLogan(config)
  }

  addLogImpl(key: string, logger: ICLogger) {
    this.sLogList.set(key, logger)
  }

  private logNow(logExecute: LogExecute, tag?: T, message?: string, error?: Error) {
    this.sLogList.forEach((v, k) => {
      let log = this.sLogList.get(k)
      if (log) {
        logExecute.execute(log, tag, message, error)
      }
    })
  }

  destroy() {
    if (this.isLogan) {
      nativeCLoggerLoganDestroy()
    }
    if (this.isSaveFile) {
      nativeCLoggerFileDestroy()
    }
  }

  debug(content: string): void;

  debug(content: string, tag: T): void;

  debug(content: string, tag: T, error: Error): void;

  debug(content: string, tag?: T, error?: Error) {
    this.logNow(this.logExecuteD, tag, content, error)
  }

  info(content: string): void;

  info(content: string, tag: T): void;

  info(content: string, tag: T, error: Error): void;

  info(content: string, tag?: T, error?: Error) {
    this.logNow(this.logExecuteI, tag, content, error)
  }

  verbose(content: string): void;

  verbose(content: string, tag: T): void;

  verbose(content: string, tag: T, error: Error): void;

  verbose(content: string, tag?: T, error?: Error) {
    this.logNow(this.logExecuteV, tag, content, error)
  }

  warn(content: string): void;

  warn(content: string, tag: T): void;

  warn(content: string, tag: T, error: Error): void;

  warn(content: string, tag?: T, error?: Error) {
    this.logNow(this.logExecuteW, tag, content, error)
  }

  error(content: string): void;

  error(content: string, tag: T): void;

  error(content: string, tag: T, error: Error): void;

  error(content: string, tag?: T, error?: Error) {
    this.logNow(this.logExecuteE, tag, content, error)
  }

  crash(content: string): void;

  crash(content: string, tag: T): void;

  crash(content: string, tag: T, error: Error): void;

  crash(content: string, tag?: T, error?: Error) {
    this.logNow(this.logExecuteCrash, tag, content, error)
  }

  wtf(content: string): void;

  wtf(content: string, tag: T): void;

  wtf(content: string, tag: T, error: Error): void;

  wtf(content: string, tag?: T, error?: Error) {
    this.logNow(this.logExecuteWtf, tag, content, error)
  }
}