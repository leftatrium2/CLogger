package com.ellaclub.clogger;

import java.io.File;

public class CLoggerConfig {
    private boolean saveToDisk;
    private File saveToDiskLog;
    private boolean logan;
    private File loganCache;
    private File loganDir;
    private int loganMaxFile;
    private int loganMaxDay;
    private boolean loganUseFakeTime;
    private boolean loganIsDebug;
    private boolean printable;
    private boolean ismethodinfo;
    private String loganEncryptKey16;
    private String loganEncryptIv16;

    private CLoggerConfig(Builder builder) {
        this.saveToDisk = builder.saveToDisk;
        this.logan = builder.logan;
        this.printable = builder.printable;
        this.saveToDiskLog = builder.saveToDiskLog;
        this.loganCache = builder.loganCache;
        this.loganDir = builder.loganDir;
        this.loganMaxFile = builder.loganMaxFile;
        this.loganMaxDay = builder.loganMaxDay;
        this.loganIsDebug = builder.loganIsDebug;
        this.ismethodinfo = builder.ismethodinfo;
        this.loganUseFakeTime = builder.loganUseFakeTime;
        this.loganEncryptKey16 = builder.loganEncryptKey16;
        this.loganEncryptIv16 = builder.loganEncryptIv16;
    }

    public static Builder builder() {
        return new Builder();
    }

    public boolean loganUseFakeTime() {
        return this.loganUseFakeTime;
    }

    public boolean isSaveToDisk() {
        return saveToDisk;
    }

    public boolean isLogan() {
        return logan;
    }

    public boolean isPrintable() {
        return printable;
    }

    public File getSaveToDiskLog() {
        return saveToDiskLog;
    }

    public File getLoganCache() {
        return loganCache;
    }

    public File getLoganDir() {
        return loganDir;
    }

    public int getLoganMaxFile() {
        return loganMaxFile;
    }

    public int getLoganMaxDay() {
        return loganMaxDay;
    }

    public boolean getLoganIsDebug() {
        return loganIsDebug;
    }

    public boolean ismethodinfo() {
        return ismethodinfo;
    }

    public String getLoganEncryptKey16() {
        return loganEncryptKey16;
    }

    public String getLoganEncryptIv16() {
        return loganEncryptIv16;
    }

    public static class Builder {
        //在debug以及测试环境中，存到外存，默认不存
        private boolean saveToDisk = false;
        //存到logan中，默认不存
        private boolean logan = false;
        //直接控制台输出 -- 默认开启
        private boolean printable = true;
        private File saveToDiskLog = null;
        private File loganCache = null;
        private File loganDir = null;
        private int loganMaxFile = 10 * 1024 * 1024; //默认10M
        private int loganMaxDay = 10;//默认保存10天
        private boolean loganIsDebug = false; //默认关闭debug
        private boolean ismethodinfo = false; //默认关闭method
        private boolean loganUseFakeTime = false; //默认关闭faketime
        private String loganEncryptKey16 = "0123456789012345";
        private String loganEncryptIv16 = "0123456789012345";

        public Builder loganUseFakeTime(boolean loganUseFakeTime) {
            this.loganUseFakeTime = loganUseFakeTime;
            return this;
        }

        public Builder saveToDisk(boolean saveToDisk) {
            this.saveToDisk = saveToDisk;
            return this;
        }

        public Builder logan(boolean logan) {
            this.logan = logan;
            return this;
        }

        public Builder printable(boolean printable) {
            this.printable = printable;
            return this;
        }

        public Builder saveToDiskLogPath(File saveToDiskLogPath) {
            this.saveToDiskLog = saveToDiskLogPath;
            return this;
        }

        public Builder loganCachePath(File loganCachePath) {
            this.loganCache = loganCachePath;
            return this;
        }

        public Builder loganDirPath(File loganDirPath) {
            this.loganDir = loganDirPath;
            return this;
        }

        public Builder loganMaxFile(int loganMaxFile) {
            this.loganMaxFile = loganMaxFile;
            return this;
        }

        public Builder loganMaxDay(int loganMaxDay) {
            this.loganMaxDay = loganMaxDay;
            return this;
        }

        public Builder loganIsDebug(boolean loganIsDebug) {
            this.loganIsDebug = loganIsDebug;
            return this;
        }

        public Builder ismethodinfo(boolean ismethodinfo) {
            this.ismethodinfo = ismethodinfo;
            return this;
        }

        public Builder loganEncryptKey16(String encryptKey16) {
            if (encryptKey16 == null || encryptKey16.length() != 16) {
                throw new IllegalArgumentException("loganEncryptKey16 must be 16 characters");
            }
            this.loganEncryptKey16 = encryptKey16;
            return this;
        }

        public Builder loganEncryptIv16(String encryptIv16) {
            if (encryptIv16 == null || encryptIv16.length() != 16) {
                throw new IllegalArgumentException("loganEncryptIv16 must be 16 characters");
            }
            this.loganEncryptIv16 = encryptIv16;
            return this;
        }


        public CLoggerConfig build() {
            return new CLoggerConfig(this);
        }
    }
}
