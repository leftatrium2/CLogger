import { CLoggerLevel } from '../util/CLoggerLevel'

export interface T {
  tag(): string
}

export interface ICLogger {
  enable(): boolean

  onLog(
    logLevel: CLoggerLevel,
    tag?: T,
    message?: string,
    error?: Error
  ): void
}