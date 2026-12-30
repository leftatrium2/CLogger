import com.vanniktech.maven.publish.AndroidSingleVariantLibrary
import com.vanniktech.maven.publish.JavadocJar
import com.vanniktech.maven.publish.SourcesJar
plugins {
    alias(libs.plugins.android.library)
    id("com.vanniktech.maven.publish") version "0.37.0"
}

android {
    namespace = "com.ellaclub.clogger"
    ndkVersion = "28.2.13676358"
    compileSdk = 35

    defaultConfig {
        minSdk = 24
        aarMetadata {
            minCompileSdk = 24
        }
        consumerProguardFiles("consumer-rules.pro")
        externalNativeBuild {
            cmake {
                arguments += "-DANDROID_STL=none"
            }
        }
        ndk {
            abiFilters += listOf("armeabi-v7a", "arm64-v8a", "x86", "x86_64")
        }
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

    compileOptions {
        sourceCompatibility = JavaVersion.VERSION_1_8
        targetCompatibility = JavaVersion.VERSION_1_8
    }
    buildFeatures {
        prefabPublishing = true
    }
    prefab {
        create("clogger") {
            headers = "src/main/cpp/prefab_include"
        }
    }
    externalNativeBuild {
        cmake {
            path = file("src/main/cpp/CMakeLists.txt")
            version = "3.22.1"
        }
    }
}

mavenPublishing {
    // 直连 Sonatype Central Portal（传 true 可校验通过后自动发布，false 则需在网页点 Publish）
    publishToMavenCentral(automaticRelease = false)
    signAllPublications()

    // 替换为你在第 1 步认证通过的 groupId
    coordinates("io.github.leftatrium2", "clogger", "1.0.1")

    configure(
        AndroidSingleVariantLibrary(
            variant = "release",
            sourcesJar = SourcesJar.Sources(),
            javadocJar = JavadocJar.Empty(),
        )
    )

    pom {
        name.set("CLogger")
        description.set("High-performance Android C/JNI logger library based on Clogan.")
        inceptionYear.set("2025")
        url.set("https://github.com/leftatrium2/CLogger")

        licenses {
            license {
                name.set("The Apache License, Version 2.0")
                url.set("https://www.apache.org/licenses/LICENSE-2.0.txt")
            }
        }
        developers {
            developer {
                id.set("leftatrium2")
                name.set("leftatrium2")
                email.set("leftatrium2@gmail.com")
            }
        }
        scm {
            url.set("https://github.com/leftatrium2/CLogger")
            connection.set("scm:git:git://github.com/leftatrium2/CLogger.git")
            developerConnection.set("scm:git:ssh://git@github.com/leftatrium2/CLogger.git")
        }
    }
}

dependencies {
    compileOnly(libs.androidx.annotation)
}