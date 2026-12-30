//apply plugin: 'com.android.application'
//apply plugin: 'kotlin-android'
plugins {
    alias(libs.plugins.android.application)
}

android {
    namespace = "com.ellaclub.clogger_demo"
    ndkVersion = "28.2.13676358"
    compileSdk {
        version = release(37)
    }
    defaultConfig {
        applicationId = "com.ellaclub.clogger_demo"
        minSdk = 24
        targetSdk = 36
        versionCode = 1
        versionName = "1.0"
        //和splits效果相同
        ndk {
            abiFilters += listOf("armeabi-v7a", "arm64-v8a", "x86", "x86_64")
        }
        externalNativeBuild {
            cmake {
                cppFlags += ""
            }
        }
    }

    buildTypes {
        release {
            isDebuggable = false
            isMinifyEnabled = false
            proguardFiles(
                getDefaultProguardFile("proguard-android-optimize.txt"),
                "proguard-rules.pro"
            )
        }
    }

//    sourceSets {
//        getByName("main") {
//            jniLibs.srcDirs("libs")
//        }
//    }

    compileOptions {
        sourceCompatibility = JavaVersion.VERSION_17
        targetCompatibility = JavaVersion.VERSION_17
    }
    buildFeatures {
        prefab = true
    }
    externalNativeBuild {
        cmake {
            path = file("src/main/cpp/CMakeLists.txt")
            version = "3.22.1"
        }
    }
}

dependencies {
    implementation(libs.androidx.appcompat.v171)
    implementation(project(":clogger"))
}

