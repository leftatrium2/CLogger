//apply plugin: 'com.android.library'
plugins {
    alias(libs.plugins.android.library)
}

android {
    namespace = "com.ellaclub.clogger"
    compileSdk {
        version = release(37)
    }

    defaultConfig {
        minSdk = 24
//        consumerProguardFiles "consumer-rules.pro"
    }

    buildTypes {
        release {
            isMinifyEnabled = false
            proguardFiles(
                getDefaultProguardFile("proguard-android-optimize.txt"),
                "proguard-rules.pro"
            )
        }
    }
    sourceSets {
        getByName("main") {
            jniLibs.srcDirs("libs")
        }
    }
    compileOptions {
        sourceCompatibility = JavaVersion.VERSION_17
        targetCompatibility = JavaVersion.VERSION_17
    }
}

dependencies {
    implementation(libs.androidx.appcompat.v171)
}