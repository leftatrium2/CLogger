import { T } from "../base/ILog"

export class CLoggerUtils {
  static parseTAG(appTag?: T) {
    return "CLogger::" + appTag?.tag() || "DEFAULT"
  }
}