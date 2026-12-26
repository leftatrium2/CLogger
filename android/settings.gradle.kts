pluginManagement {
    repositories {
        maven { url = uri("https://mirrors.huaweicloud.com/repository/maven/") }
        gradlePluginPortal()
        mavenCentral()
    }
    resolutionStrategy {
        eachPlugin {
            if (requested.id.id == "therouter") {
                useModule("cn.therouter:plugin:${requested.version}")
            }
        }
    }
}
rootProject.name = "CLogger"
dependencyResolutionManagement {
    repositoriesMode.set(RepositoriesMode.FAIL_ON_PROJECT_REPOS)
    repositories {
        maven { url = uri("https://mirrors.huaweicloud.com/repository/maven/") }
        maven { url = uri("https://www.jitpack.io") }
        gradlePluginPortal()
        mavenCentral()
    }
}

include(":app")
include(":clogger")
