plugins {
    id("java")
}

group = "org.example"
version = "1.0-SNAPSHOT"

repositories {
    mavenCentral()
}

dependencies {
    implementation("org.apache.cxf:cxf-rt-frontend-jaxws:4.0.5")
    implementation("org.apache.cxf:cxf-rt-transports-http-jetty:4.0.5")

    testImplementation(platform("org.junit:junit-bom:6.0.0"))
    testImplementation("org.junit.jupiter:junit-jupiter")
    testRuntimeOnly("org.junit.platform:junit-platform-launcher")
}

tasks.register<JavaExec>("runServidor") {
    classpath = sourceSets["main"].runtimeClasspath
    mainClass.set("Servidor")
}

tasks.register<JavaExec>("runCliente") {
    classpath = sourceSets["main"].runtimeClasspath
    mainClass.set("Cliente")
    standardInput = System.`in`
}

tasks.test {
    useJUnitPlatform()
}