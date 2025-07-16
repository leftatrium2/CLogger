import { T } from "snlogger/src/main/ets/base/ILog"

export class Module1Tag implements T {
  tag(): string {
    throw new Error("Method not implemented.");
  }
}