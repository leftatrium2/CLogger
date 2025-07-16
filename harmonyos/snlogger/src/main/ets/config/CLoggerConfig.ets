export class CLoggerConfig {
  // 开关项
  saveToDisk: boolean = false
  logan: boolean = false
  printable: boolean = false
  // logan 配置项
  loganMaxFile: number = 0
  loganMaxDay: number = 30
  loganUseFakeTime: boolean = false
  loganIsDebug: boolean = false
  loganCache: string = ""
  loganDir: string = ""
  // file 配置项
  saveToDiskLog: string = ""
  // 控制台配置项
}