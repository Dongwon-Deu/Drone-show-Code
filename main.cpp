#define _CRT_SECURE_NO_WARNINGS
#include <GL/glut.h>
#include <cmath>
#include <vector>
#include <ctime>
#include <cstring>
#include <cstdio>
#include <cstdlib>

struct Drone {
    float x, y, z;
    float targetX, targetY, targetZ;
    float r, g, b;
    float speed;
};

std::vector<Drone> drones;
const int NUM_DRONES = 8000;
int currentScene = 0;
float sceneTime = 0.0f;
bool isPlaying = true;
float cameraAngle = 0.0f;
float cameraHeight = 5.0f;
float cameraDistance = 30.0f;
bool autoRotate = false;

const float SCENE_DURATIONS[] = { 6.0f, 7.0f, 8.0f, 8.0f, 8.5f, 6.0f, 7.0f, 8.0f };
const char* SCENE_NAMES[] = {
    "1. Winter Opening: First Snow",
    "2. Christmas Town",
    "3. Santa is Coming!",
    "4. Christmas Tree",
    "5. Symbol Parade",
    "6. Merry Christmas",
    "7. Hope Star",
    "8. Grand Finale"
};

void initDrones() {
    drones.clear();
    for (int i = 0; i < NUM_DRONES; i++) {
        Drone d;
        d.x = (rand() % 2000 - 1000) / 100.0f;
        d.y = (rand() % 2000 - 1000) / 100.0f;
        d.z = (rand() % 2000 - 1000) / 100.0f;
        d.targetX = d.x;
        d.targetY = d.y;
        d.targetZ = d.z;
        d.r = 1.0f;
        d.g = 1.0f;
        d.b = 1.0f;
        d.speed = 0.015f + (rand() % 100) / 6000.0f;
        drones.push_back(d);
    }
}

void createSnowflakePattern() {
    int layers = 15;
    int dronesPerLayer = NUM_DRONES / layers;

    for (int layer = 0; layer < layers; layer++) {
        float layerRadius = 2.5f + layer * 1.2f;

        for (int i = 0; i < dronesPerLayer; i++) {
            int idx = layer * dronesPerLayer + i;
            if (idx >= NUM_DRONES) break;

            float angle = (i * 360.0f / dronesPerLayer) * 3.14159f / 180.0f;
            float armAngle = floor(angle / (3.14159f / 3.0f)) * (3.14159f / 3.0f);
            float localAngle = angle - armAngle;
            float r = layerRadius * (1.0f - 0.3f * sin(localAngle * 3.0f));

            drones[idx].targetX = cos(angle) * r;
            drones[idx].targetY = sin(angle) * r;
            drones[idx].targetZ = (layer % 3) * 0.3f - 0.3f;

            drones[idx].r = 0.9f + (rand() % 10) / 100.0f;
            drones[idx].g = 0.95f + (rand() % 5) / 100.0f;
            drones[idx].b = 1.0f;
        }
    }
}

void createChristmasTown() {
    int idx = 0;
    int numBuildings = 12;

    for (int building = 0; building < numBuildings; building++) {
        float baseX = -18.0f + building * 3.2f;
        float depth = (building % 3) * 3.0f - 3.0f;
        float heightVariation = 3.0f + (rand() % 100) / 25.0f;
        int dronesPerBuilding = 2500;

        for (int i = 0; i < dronesPerBuilding; i++) {
            if (idx >= NUM_DRONES) break;

            float x = baseX + (i % 10) * 0.25f;
            float y = -3.0f + (i / 10) * 0.35f;
            if (y > heightVariation) y = heightVariation;

            drones[idx].targetX = x;
            drones[idx].targetY = y;
            drones[idx].targetZ = depth + (rand() % 10) * 0.1f;

            if ((i % 10 >= 2 && i % 10 <= 3) || (i % 10 >= 6 && i % 10 <= 7)) {
                if ((i / 10) % 3 == 1) {
                    drones[idx].r = 1.0f;
                    drones[idx].g = 1.0f;
                    drones[idx].b = 0.7f;
                }
                else {
                    drones[idx].r = 0.3f;
                    drones[idx].g = 0.3f;
                    drones[idx].b = 0.4f;
                }
            }
            else {
                drones[idx].r = 0.3f;
                drones[idx].g = 0.3f;
                drones[idx].b = 0.4f;
            }
            idx++;
        }
    }

    while (idx < NUM_DRONES) {
        drones[idx].targetX = (rand() % 4000 - 2000) / 100.0f;
        drones[idx].targetY = (rand() % 600) / 100.0f + 5.0f;
        drones[idx].targetZ = -8.0f - (rand() % 20) / 10.0f;
        drones[idx].r = 0.2f;
        drones[idx].g = 0.2f;
        drones[idx].b = 0.3f;
        idx++;
    }
}

void createSantaSleigh() {
    int idx = 0;

    // 썰매 (더 곡선적이고 입체적으로)
    for (int i = 0; i < 3000; i++) {
        if (idx >= NUM_DRONES) break;
        int row = i / 100;
        int col = i % 100;
        float t = col / 100.0f;
        float x = -12.0f + t * 10.0f;
        float y = 0.2f + sin(t * 3.14159f) * 0.6f + (row / 30.0f) * 0.5f;
        float z = (row / 30.0f - 0.5f) * 1.2f;

        drones[idx].targetX = x;
        drones[idx].targetY = y;
        drones[idx].targetZ = z;

        if (row < 3 || row > 27) {
            drones[idx].r = 0.9f;
            drones[idx].g = 0.7f;
            drones[idx].b = 0.1f;
        }
        else {
            drones[idx].r = 0.6f;
            drones[idx].g = 0.2f;
            drones[idx].b = 0.1f;
        }
        idx++;
    }

    float santaX = -1.0f;
    float santaY = 1.5f;

    // 산타 몸통 (더 입체적으로)
    for (int i = 0; i < 4000; i++) {
        if (idx >= NUM_DRONES) break;
        float theta = (i % 60) / 60.0f * 2.0f * 3.14159f;
        float h = (i / 60) / 66.67f;
        float r = 0.7f - h * 0.3f;

        drones[idx].targetX = santaX + cos(theta) * r;
        drones[idx].targetY = santaY + h * 2.0f;
        drones[idx].targetZ = sin(theta) * r;
        drones[idx].r = 1.0f;
        drones[idx].g = 0.0f;
        drones[idx].b = 0.0f;
        idx++;
    }

    // 산타 다리
    for (int leg = 0; leg < 2; leg++) {
        for (int i = 0; i < 400; i++) {
            if (idx >= NUM_DRONES) break;
            float theta = (i % 20) / 20.0f * 2.0f * 3.14159f;
            float h = (i / 20) / 20.0f;
            float legX = santaX + (leg == 0 ? -0.3f : 0.3f);

            drones[idx].targetX = legX + cos(theta) * 0.15f;
            drones[idx].targetY = santaY - h * 1.5f;
            drones[idx].targetZ = sin(theta) * 0.15f;
            drones[idx].r = 1.0f;
            drones[idx].g = 0.0f;
            drones[idx].b = 0.0f;
            idx++;
        }
    }

    // 산타 팔 (곡선으로)
    for (int arm = 0; arm < 2; arm++) {
        for (int i = 0; i < 500; i++) {
            if (idx >= NUM_DRONES) break;
            float t = i / 500.0f;
            float armX = santaX + (arm == 0 ? -0.7f : 0.7f) - t * (arm == 0 ? 0.8f : -0.8f);
            float armY = santaY + 1.2f - t * 0.8f;
            float theta = (i % 10) / 10.0f * 2.0f * 3.14159f;

            drones[idx].targetX = armX + cos(theta) * 0.12f;
            drones[idx].targetY = armY;
            drones[idx].targetZ = sin(theta) * 0.12f;
            drones[idx].r = 1.0f;
            drones[idx].g = 0.0f;
            drones[idx].b = 0.0f;
            idx++;
        }
    }

    // 벨트
    for (int i = 0; i < 300; i++) {
        if (idx >= NUM_DRONES) break;
        float theta = i / 300.0f * 2.0f * 3.14159f;
        drones[idx].targetX = santaX + cos(theta) * 0.72f;
        drones[idx].targetY = santaY + 0.3f;
        drones[idx].targetZ = sin(theta) * 0.72f;
        drones[idx].r = 0.1f;
        drones[idx].g = 0.1f;
        drones[idx].b = 0.1f;
        idx++;
    }

    // 벨트 버클
    for (int i = 0; i < 150; i++) {
        if (idx >= NUM_DRONES) break;
        int row = i / 15;
        int col = i % 15;
        float x = santaX - 0.15f + (col / 15.0f) * 0.3f;
        float y = santaY + 0.25f + (row / 10.0f) * 0.25f;

        drones[idx].targetX = x;
        drones[idx].targetY = y;
        drones[idx].targetZ = 0.75f;
        drones[idx].r = 1.0f;
        drones[idx].g = 0.84f;
        drones[idx].b = 0.0f;
        idx++;
    }

    // 산타 머리 (구형)
    for (int i = 0; i < 2500; i++) {
        if (idx >= NUM_DRONES) break;
        float theta = (i % 50) / 50.0f * 2.0f * 3.14159f;
        float phi = (i / 50) / 50.0f * 3.14159f;
        float r = 0.6f;

        drones[idx].targetX = santaX + r * sin(phi) * cos(theta);
        drones[idx].targetY = santaY + 2.5f + r * cos(phi);
        drones[idx].targetZ = r * sin(phi) * sin(theta);
        drones[idx].r = 1.0f;
        drones[idx].g = 0.85f;
        drones[idx].b = 0.75f;
        idx++;
    }

    // 산타 수염 (아래쪽 반구)
    for (int i = 0; i < 1200; i++) {
        if (idx >= NUM_DRONES) break;
        float theta = (i % 40) / 40.0f * 2.0f * 3.14159f;
        float phi = 3.14159f / 2.0f + (i / 40) / 30.0f * 3.14159f / 2.0f;
        float r = 0.65f;

        drones[idx].targetX = santaX + r * sin(phi) * cos(theta);
        drones[idx].targetY = santaY + 2.5f + r * cos(phi);
        drones[idx].targetZ = r * sin(phi) * sin(theta);
        drones[idx].r = 1.0f;
        drones[idx].g = 1.0f;
        drones[idx].b = 1.0f;
        idx++;
    }

    // 산타 모자 (원뿔형)
    for (int i = 0; i < 2000; i++) {
        if (idx >= NUM_DRONES) break;
        float theta = (i % 40) / 40.0f * 2.0f * 3.14159f;
        float h = (i / 40) / 50.0f;
        float r = 0.7f * (1.0f - h);

        drones[idx].targetX = santaX + cos(theta) * r;
        drones[idx].targetY = santaY + 3.1f + h * 1.0f;
        drones[idx].targetZ = sin(theta) * r;

        if (h > 0.85f) {
            drones[idx].r = 1.0f;
            drones[idx].g = 1.0f;
            drones[idx].b = 1.0f;
        }
        else {
            drones[idx].r = 1.0f;
            drones[idx].g = 0.0f;
            drones[idx].b = 0.0f;
        }
        idx++;
    }

    // 모자 테두리
    for (int i = 0; i < 200; i++) {
        if (idx >= NUM_DRONES) break;
        float theta = i / 200.0f * 2.0f * 3.14159f;
        drones[idx].targetX = santaX + cos(theta) * 0.75f;
        drones[idx].targetY = santaY + 3.1f;
        drones[idx].targetZ = sin(theta) * 0.75f;
        drones[idx].r = 1.0f;
        drones[idx].g = 1.0f;
        drones[idx].b = 1.0f;
        idx++;
    }

    // 산타 눈
    for (int eye = 0; eye < 2; eye++) {
        float eyeX = santaX + (eye == 0 ? -0.25f : 0.25f);
        for (int i = 0; i < 80; i++) {
            if (idx >= NUM_DRONES) break;
            float angle = i / 80.0f * 2.0f * 3.14159f;
            float r = 0.1f;
            drones[idx].targetX = eyeX + cos(angle) * r;
            drones[idx].targetY = santaY + 2.7f + sin(angle) * r;
            drones[idx].targetZ = 0.62f;
            drones[idx].r = 0.0f;
            drones[idx].g = 0.0f;
            drones[idx].b = 0.0f;
            idx++;
        }
    }

    // 선물 자루 (입체적으로)
    for (int i = 0; i < 2500; i++) {
        if (idx >= NUM_DRONES) break;
        float theta = (i % 40) / 40.0f * 2.0f * 3.14159f;
        float h = (i / 40) / 62.5f;
        float r = 0.5f + sin(h * 3.14159f) * 0.3f;

        drones[idx].targetX = santaX - 2.0f + cos(theta) * r;
        drones[idx].targetY = santaY + h * 2.5f - 0.5f;
        drones[idx].targetZ = sin(theta) * r;
        drones[idx].r = 0.6f;
        drones[idx].g = 0.3f;
        drones[idx].b = 0.1f;
        idx++;
    }

    // 순록들 (4마리, 더 입체적으로)
    for (int deer = 0; deer < 4; deer++) {
        float deerX = 3.0f + deer * 3.0f;

        // 순록 몸통 (구형)
        for (int i = 0; i < 1500; i++) {
            if (idx >= NUM_DRONES) break;
            float theta = (i % 30) / 30.0f * 2.0f * 3.14159f;
            float phi = (i / 30) / 50.0f * 3.14159f;
            float r = 0.5f;

            drones[idx].targetX = deerX + r * sin(phi) * cos(theta);
            drones[idx].targetY = 2.0f + r * cos(phi);
            drones[idx].targetZ = r * sin(phi) * sin(theta);

            if (deer == 0 && i < 150) {
                drones[idx].r = 1.0f;
                drones[idx].g = 0.1f;
                drones[idx].b = 0.1f;
            }
            else {
                drones[idx].r = 0.55f;
                drones[idx].g = 0.35f;
                drones[idx].b = 0.2f;
            }
            idx++;
        }

        // 순록 목과 머리
        for (int i = 0; i < 600; i++) {
            if (idx >= NUM_DRONES) break;
            float theta = (i % 20) / 20.0f * 2.0f * 3.14159f;
            float h = (i / 20) / 30.0f;
            float r = 0.2f - h * 0.05f;

            drones[idx].targetX = deerX + 0.5f + h * 0.6f + cos(theta) * r;
            drones[idx].targetY = 2.0f + h * 1.5f;
            drones[idx].targetZ = sin(theta) * r;
            drones[idx].r = 0.5f;
            drones[idx].g = 0.3f;
            drones[idx].b = 0.2f;
            idx++;
        }

        // 루돌프 코 (첫 번째 순록만)
        if (deer == 0) {
            for (int i = 0; i < 100; i++) {
                if (idx >= NUM_DRONES) break;
                float theta = (i % 10) / 10.0f * 2.0f * 3.14159f;
                float phi = (i / 10) / 10.0f * 3.14159f;
                float r = 0.15f;

                drones[idx].targetX = deerX + 1.3f + r * sin(phi) * cos(theta);
                drones[idx].targetY = 3.5f + r * cos(phi);
                drones[idx].targetZ = r * sin(phi) * sin(theta);
                drones[idx].r = 1.0f;
                drones[idx].g = 0.0f;
                drones[idx].b = 0.0f;
                idx++;
            }
        }

        // 순록 뿔
        for (int horn = 0; horn < 2; horn++) {
            float hornZ = (horn == 0 ? -0.3f : 0.3f);
            for (int i = 0; i < 150; i++) {
                if (idx >= NUM_DRONES) break;
                float t = i / 150.0f;
                drones[idx].targetX = deerX + 1.0f - t * 0.3f;
                drones[idx].targetY = 3.5f + t * 0.8f;
                drones[idx].targetZ = hornZ + t * (horn == 0 ? -0.4f : 0.4f);
                drones[idx].r = 0.4f;
                drones[idx].g = 0.3f;
                drones[idx].b = 0.2f;
                idx++;
            }
        }

        // 순록 다리
        for (int leg = 0; leg < 4; leg++) {
            float legX = deerX + (leg % 2 == 0 ? -0.3f : 0.3f);
            float legZ = (leg < 2 ? -0.3f : 0.3f);
            for (int i = 0; i < 80; i++) {
                if (idx >= NUM_DRONES) break;
                float h = i / 80.0f;
                drones[idx].targetX = legX;
                drones[idx].targetY = 1.5f - h * 1.5f;
                drones[idx].targetZ = legZ;
                drones[idx].r = 0.5f;
                drones[idx].g = 0.3f;
                drones[idx].b = 0.2f;
                idx++;
            }
        }
    }

    // 배경 별들
    while (idx < NUM_DRONES) {
        drones[idx].targetX = (rand() % 4000 - 2000) / 100.0f;
        drones[idx].targetY = (rand() % 1000) / 100.0f + 3.0f;
        drones[idx].targetZ = -2.0f - (rand() % 30) / 10.0f;
        drones[idx].r = 1.0f;
        drones[idx].g = 1.0f;
        drones[idx].b = 1.0f;
        idx++;
    }
}

void createChristmasTree() {
    int idx = 0;

    // 트리 본체
    for (int i = 0; i < 28000; i++) {
        if (idx >= NUM_DRONES) break;

        float t = i / 28000.0f;
        float height = t * 10.0f - 5.0f;
        float radius = (5.0f - height) * 0.4f;
        if (radius < 0.1f) radius = 0.1f;

        float angle = (i * 137.508f) * 3.14159f / 180.0f;
        float layerRadius = radius * (0.9f + 0.1f * sin(i * 0.1f));

        drones[idx].targetX = cos(angle) * layerRadius;
        drones[idx].targetY = height;
        drones[idx].targetZ = sin(angle) * layerRadius;

        if (i % 11 == 0) {
            drones[idx].r = 1.0f;
            drones[idx].g = 0.0f;
            drones[idx].b = 0.0f;
        }
        else if (i % 13 == 0) {
            drones[idx].r = 1.0f;
            drones[idx].g = 0.84f;
            drones[idx].b = 0.0f;
        }
        else if (i % 17 == 0) {
            drones[idx].r = 0.2f;
            drones[idx].g = 0.4f;
            drones[idx].b = 1.0f;
        }
        else if (i % 19 == 0) {
            drones[idx].r = 1.0f;
            drones[idx].g = 1.0f;
            drones[idx].b = 1.0f;
        }
        else {
            drones[idx].r = 0.1f;
            drones[idx].g = 0.8f;
            drones[idx].b = 0.1f;
        }
        idx++;
    }

    // 트리 꼭대기 별
    float starY = 6.2f;
    float outerR = 1.5f;
    float innerR = 0.65f;

    for (int point = 0; point < 5; point++) {
        float angle1 = (point * 72.0f - 90.0f) * 3.14159f / 180.0f;
        float angle2 = ((point + 1) * 72.0f - 90.0f) * 3.14159f / 180.0f;
        float angleInner = (point * 72.0f + 36.0f - 90.0f) * 3.14159f / 180.0f;

        for (int i = 0; i < 60 && idx < NUM_DRONES; i++) {
            float t = i / 60.0f;
            float x = cos(angle1) * outerR * (1.0f - t) + cos(angleInner) * innerR * t;
            float y = sin(angle1) * outerR * (1.0f - t) + sin(angleInner) * innerR * t;

            drones[idx].targetX = x;
            drones[idx].targetY = starY + y;
            drones[idx].targetZ = 0.0f;
            drones[idx].r = 1.0f;
            drones[idx].g = 0.95f;
            drones[idx].b = 0.0f;
            idx++;
        }

        for (int i = 0; i < 60 && idx < NUM_DRONES; i++) {
            float t = i / 60.0f;
            float x = cos(angleInner) * innerR * (1.0f - t) + cos(angle2) * outerR * t;
            float y = sin(angleInner) * innerR * (1.0f - t) + sin(angle2) * outerR * t;

            drones[idx].targetX = x;
            drones[idx].targetY = starY + y;
            drones[idx].targetZ = 0.0f;
            drones[idx].r = 1.0f;
            drones[idx].g = 0.95f;
            drones[idx].b = 0.0f;
            idx++;
        }
    }

    for (int layer = 0; layer < 3; layer++) {
        float r = 0.2f + layer * 0.15f;
        for (int i = 0; i < 40 && idx < NUM_DRONES; i++) {
            float angle = i / 40.0f * 2.0f * 3.14159f;
            drones[idx].targetX = cos(angle) * r;
            drones[idx].targetY = starY + sin(angle) * r;
            drones[idx].targetZ = 0.0f;
            drones[idx].r = 1.0f;
            drones[idx].g = 1.0f;
            drones[idx].b = 0.8f;
            idx++;
        }
    }

    for (int ray = 0; ray < 5; ray++) {
        float angle = (ray * 72.0f - 90.0f) * 3.14159f / 180.0f;
        for (int i = 0; i < 30 && idx < NUM_DRONES; i++) {
            float t = i / 30.0f;
            float r = t * outerR;
            drones[idx].targetX = cos(angle) * r;
            drones[idx].targetY = starY + sin(angle) * r;
            drones[idx].targetZ = 0.0f;
            drones[idx].r = 1.0f;
            drones[idx].g = 0.9f;
            drones[idx].b = 0.0f;
            idx++;
        }
    }

    while (idx < NUM_DRONES) {
        if ((NUM_DRONES - idx) > 1000) {
            float height = (rand() % 1000) / 100.0f - 5.0f;
            float radius = (5.0f - height) * 0.4f;
            float angle = (rand() % 360) * 3.14159f / 180.0f;

            drones[idx].targetX = cos(angle) * radius * 0.95f;
            drones[idx].targetY = height;
            drones[idx].targetZ = sin(angle) * radius * 0.95f;
            drones[idx].r = 0.1f;
            drones[idx].g = 0.75f;
            drones[idx].b = 0.1f;
        }
        else {
            float angle = (rand() % 360) * 3.14159f / 180.0f;
            float r = 1.6f + (rand() % 50) / 100.0f;
            drones[idx].targetX = cos(angle) * r;
            drones[idx].targetY = starY + sin(angle) * r;
            drones[idx].targetZ = 0.0f;
            drones[idx].r = 1.0f;
            drones[idx].g = 1.0f;
            drones[idx].b = 0.9f;
        }
        idx++;
    }
}

void createSymbolParade() {
    int symbolIndex = (int)(sceneTime / 1.4f) % 6;
    int idx = 0;

    if (symbolIndex == 0) {
        // 눈사람
        for (int section = 0; section < 3; section++) {
            float yBase = -2.0f + section * 2.2f;
            float radius = 1.2f - section * 0.25f;
            int dronesPerSection = 3000;

            for (int i = 0; i < dronesPerSection; i++) {
                if (idx >= NUM_DRONES) break;
                float theta = (i % 50) / 50.0f * 2.0f * 3.14159f;
                float phi = (i / 50) / 60.0f * 3.14159f;

                drones[idx].targetX = radius * sin(phi) * cos(theta);
                drones[idx].targetY = yBase + radius * cos(phi);
                drones[idx].targetZ = radius * sin(phi) * sin(theta);
                drones[idx].r = 1.0f;
                drones[idx].g = 1.0f;
                drones[idx].b = 1.0f;
                idx++;
            }
        }

        for (int eye = 0; eye < 2; eye++) {
            for (int i = 0; i < 80; i++) {
                if (idx >= NUM_DRONES) break;
                float angle = i / 80.0f * 2.0f * 3.14159f;
                drones[idx].targetX = (eye == 0 ? -0.35f : 0.35f) + cos(angle) * 0.12f;
                drones[idx].targetY = 2.8f + sin(angle) * 0.12f;
                drones[idx].targetZ = 0.9f;
                drones[idx].r = 0.0f;
                drones[idx].g = 0.0f;
                drones[idx].b = 0.0f;
                idx++;
            }
        }
    }
    else if (symbolIndex == 1) {
        // 선물 상자
        for (int x = 0; x < 80; x++) {
            for (int y = 0; y < 80; y++) {
                for (int z = 0; z < 80; z++) {
                    if (idx >= NUM_DRONES) break;
                    bool isEdge = (x == 0 || x == 79 || y == 0 || y == 79 || z == 0 || z == 79);
                    bool isRibbon = (x > 37 && x < 43) || (z > 37 && z < 43);

                    if (isEdge || isRibbon) {
                        drones[idx].targetX = (x - 40) * 0.08f;
                        drones[idx].targetY = (y - 40) * 0.08f;
                        drones[idx].targetZ = (z - 40) * 0.08f;
                        drones[idx].r = isRibbon ? 1.0f : 1.0f;
                        drones[idx].g = isRibbon ? 0.84f : 0.0f;
                        drones[idx].b = isRibbon ? 0.0f : 0.0f;
                        idx++;
                    }
                }
            }
        }
    }
    else if (symbolIndex == 2) {
        // 크리스마스 종
        for (int i = 0; i < 8000; i++) {
            if (idx >= NUM_DRONES) break;
            float theta = (i % 80) / 80.0f * 2.0f * 3.14159f;
            float h = (i / 80) / 100.0f;
            float r = 1.5f + sin(h * 3.14159f) * 1.2f;

            drones[idx].targetX = cos(theta) * r;
            drones[idx].targetY = h * 6.0f - 3.0f;
            drones[idx].targetZ = sin(theta) * r;
            drones[idx].r = 1.0f;
            drones[idx].g = 0.84f;
            drones[idx].b = 0.0f;
            idx++;
        }
    }
    else if (symbolIndex == 3) {
        // 캔디케인
        for (int i = 0; i < 10000; i++) {
            if (idx >= NUM_DRONES) break;
            float t = i / 10000.0f;
            float angle = t * 10.0f * 3.14159f;
            float height = -5.0f + t * 10.0f;
            float radius = 0.5f + (height > 1.0f ? (3.0f - height) * 0.4f : 0.4f);

            drones[idx].targetX = cos(angle) * radius;
            drones[idx].targetY = height;
            drones[idx].targetZ = sin(angle) * radius;

            if ((int)(t * 30.0f) % 2 == 0) {
                drones[idx].r = 1.0f;
                drones[idx].g = 1.0f;
                drones[idx].b = 1.0f;
            }
            else {
                drones[idx].r = 1.0f;
                drones[idx].g = 0.0f;
                drones[idx].b = 0.0f;
            }
            idx++;
        }
    }
    else if (symbolIndex == 4) {
        // 루돌프
        for (int i = 0; i < 5000; i++) {
            if (idx >= NUM_DRONES) break;
            float theta = (i % 60) / 60.0f * 2.0f * 3.14159f;
            float phi = (i / 60) / 83.33f * 3.14159f;

            drones[idx].targetX = 1.8f * sin(phi) * cos(theta);
            drones[idx].targetY = 1.4f * cos(phi);
            drones[idx].targetZ = 1.8f * sin(phi) * sin(theta);
            drones[idx].r = 0.6f;
            drones[idx].g = 0.4f;
            drones[idx].b = 0.2f;
            idx++;
        }
    }
    else {
        // 천사
        for (int i = 0; i < 3000; i++) {
            if (idx >= NUM_DRONES) break;
            float theta = (i % 40) / 40.0f * 2.0f * 3.14159f;
            float h = (i / 40) / 75.0f;
            float r = 0.5f + h * 0.3f;

            drones[idx].targetX = cos(theta) * r;
            drones[idx].targetY = -1.0f + h * 3.0f;
            drones[idx].targetZ = sin(theta) * r;
            drones[idx].r = 1.0f;
            drones[idx].g = 1.0f;
            drones[idx].b = 1.0f;
            idx++;
        }
    }

    while (idx < NUM_DRONES) {
        drones[idx].targetX = (rand() % 3000 - 1500) / 100.0f;
        drones[idx].targetY = (rand() % 1000) / 100.0f;
        drones[idx].targetZ = -5.0f - (rand() % 30) / 10.0f;
        drones[idx].r = 0.2f;
        drones[idx].g = 0.2f;
        drones[idx].b = 0.3f;
        idx++;
    }
}

void createMerryChristmasText() {
    bool letterM[7][5] = {
        {1,0,0,0,1}, {1,1,0,1,1}, {1,0,1,0,1},
        {1,0,0,0,1}, {1,0,0,0,1}, {1,0,0,0,1}, {1,0,0,0,1}
    };
    bool letterE[7][4] = {
        {1,1,1,1}, {1,0,0,0}, {1,0,0,0}, {1,1,1,0},
        {1,0,0,0}, {1,0,0,0}, {1,1,1,1}
    };
    bool letterR[7][4] = {
        {1,1,1,0}, {1,0,0,1}, {1,0,0,1}, {1,1,1,0},
        {1,0,1,0}, {1,0,0,1}, {1,0,0,1}
    };
    bool letterY[7][5] = {
        {1,0,0,0,1}, {1,0,0,0,1}, {0,1,0,1,0}, {0,0,1,0,0},
        {0,0,1,0,0}, {0,0,1,0,0}, {0,0,1,0,0}
    };
    bool letterC[7][4] = {
        {0,1,1,1}, {1,0,0,0}, {1,0,0,0}, {1,0,0,0},
        {1,0,0,0}, {1,0,0,0}, {0,1,1,1}
    };
    bool letterH[7][4] = {
        {1,0,0,1}, {1,0,0,1}, {1,0,0,1}, {1,1,1,1},
        {1,0,0,1}, {1,0,0,1}, {1,0,0,1}
    };
    bool letterI[7][3] = {
        {1,1,1}, {0,1,0}, {0,1,0}, {0,1,0},
        {0,1,0}, {0,1,0}, {1,1,1}
    };
    bool letterS[7][4] = {
        {0,1,1,1}, {1,0,0,0}, {1,0,0,0}, {0,1,1,0},
        {0,0,0,1}, {0,0,0,1}, {1,1,1,0}
    };
    bool letterT[7][5] = {
        {1,1,1,1,1}, {0,0,1,0,0}, {0,0,1,0,0}, {0,0,1,0,0},
        {0,0,1,0,0}, {0,0,1,0,0}, {0,0,1,0,0}
    };
    bool letterA[7][4] = {
        {0,1,1,0}, {1,0,0,1}, {1,0,0,1}, {1,1,1,1},
        {1,0,0,1}, {1,0,0,1}, {1,0,0,1}
    };

    int idx = 0;
    float scale = 0.7f;
    int dronesPerPixel = 200;

    float startX = -15.0f;
    float yPosMerry = 3.5f;
    float yPosChristmas = -1.0f;

    // MERRY
    for (int y = 0; y < 7; y++) {
        for (int x = 0; x < 5; x++) {
            if (letterM[y][x]) {
                for (int d = 0; d < dronesPerPixel && idx < NUM_DRONES; d++) {
                    drones[idx].targetX = startX + x * scale + (d % 14) * 0.048f;
                    drones[idx].targetY = yPosMerry - y * scale + (d / 14) * 0.048f;
                    drones[idx].targetZ = 0.0f;
                    drones[idx].r = 1.0f;
                    drones[idx].g = 0.0f;
                    drones[idx].b = 0.0f;
                    idx++;
                }
            }
        }
    }
    startX += 4.0f;

    for (int y = 0; y < 7; y++) {
        for (int x = 0; x < 4; x++) {
            if (letterE[y][x]) {
                for (int d = 0; d < dronesPerPixel && idx < NUM_DRONES; d++) {
                    drones[idx].targetX = startX + x * scale + (d % 14) * 0.048f;
                    drones[idx].targetY = yPosMerry - y * scale + (d / 14) * 0.048f;
                    drones[idx].targetZ = 0.0f;
                    drones[idx].r = 1.0f;
                    drones[idx].g = 0.6f;
                    drones[idx].b = 0.0f;
                    idx++;
                }
            }
        }
    }
    startX += 3.5f;

    for (int y = 0; y < 7; y++) {
        for (int x = 0; x < 4; x++) {
            if (letterR[y][x]) {
                for (int d = 0; d < dronesPerPixel && idx < NUM_DRONES; d++) {
                    drones[idx].targetX = startX + x * scale + (d % 14) * 0.048f;
                    drones[idx].targetY = yPosMerry - y * scale + (d / 14) * 0.048f;
                    drones[idx].targetZ = 0.0f;
                    drones[idx].r = 1.0f;
                    drones[idx].g = 1.0f;
                    drones[idx].b = 0.0f;
                    idx++;
                }
            }
        }
    }
    startX += 3.5f;

    for (int y = 0; y < 7; y++) {
        for (int x = 0; x < 4; x++) {
            if (letterR[y][x]) {
                for (int d = 0; d < dronesPerPixel && idx < NUM_DRONES; d++) {
                    drones[idx].targetX = startX + x * scale + (d % 14) * 0.048f;
                    drones[idx].targetY = yPosMerry - y * scale + (d / 14) * 0.048f;
                    drones[idx].targetZ = 0.0f;
                    drones[idx].r = 0.0f;
                    drones[idx].g = 1.0f;
                    drones[idx].b = 0.0f;
                    idx++;
                }
            }
        }
    }
    startX += 3.5f;

    for (int y = 0; y < 7; y++) {
        for (int x = 0; x < 5; x++) {
            if (letterY[y][x]) {
                for (int d = 0; d < dronesPerPixel && idx < NUM_DRONES; d++) {
                    drones[idx].targetX = startX + x * scale + (d % 14) * 0.048f;
                    drones[idx].targetY = yPosMerry - y * scale + (d / 14) * 0.048f;
                    drones[idx].targetZ = 0.0f;
                    drones[idx].r = 0.0f;
                    drones[idx].g = 0.7f;
                    drones[idx].b = 1.0f;
                    idx++;
                }
            }
        }
    }

    // CHRISTMAS
    startX = -15.0f;

    for (int y = 0; y < 7; y++) {
        for (int x = 0; x < 4; x++) {
            if (letterC[y][x]) {
                for (int d = 0; d < dronesPerPixel && idx < NUM_DRONES; d++) {
                    drones[idx].targetX = startX + x * scale + (d % 14) * 0.048f;
                    drones[idx].targetY = yPosChristmas - y * scale + (d / 14) * 0.048f;
                    drones[idx].targetZ = 0.0f;
                    drones[idx].r = 1.0f;
                    drones[idx].g = 0.0f;
                    drones[idx].b = 0.6f;
                    idx++;
                }
            }
        }
    }
    startX += 3.5f;

    for (int y = 0; y < 7; y++) {
        for (int x = 0; x < 4; x++) {
            if (letterH[y][x]) {
                for (int d = 0; d < dronesPerPixel && idx < NUM_DRONES; d++) {
                    drones[idx].targetX = startX + x * scale + (d % 14) * 0.048f;
                    drones[idx].targetY = yPosChristmas - y * scale + (d / 14) * 0.048f;
                    drones[idx].targetZ = 0.0f;
                    drones[idx].r = 1.0f;
                    drones[idx].g = 0.5f;
                    drones[idx].b = 0.0f;
                    idx++;
                }
            }
        }
    }
    startX += 3.5f;

    for (int y = 0; y < 7; y++) {
        for (int x = 0; x < 4; x++) {
            if (letterR[y][x]) {
                for (int d = 0; d < dronesPerPixel && idx < NUM_DRONES; d++) {
                    drones[idx].targetX = startX + x * scale + (d % 14) * 0.048f;
                    drones[idx].targetY = yPosChristmas - y * scale + (d / 14) * 0.048f;
                    drones[idx].targetZ = 0.0f;
                    drones[idx].r = 0.5f;
                    drones[idx].g = 0.0f;
                    drones[idx].b = 1.0f;
                    idx++;
                }
            }
        }
    }
    startX += 3.5f;

    for (int y = 0; y < 7; y++) {
        for (int x = 0; x < 3; x++) {
            if (letterI[y][x]) {
                for (int d = 0; d < dronesPerPixel && idx < NUM_DRONES; d++) {
                    drones[idx].targetX = startX + x * scale + (d % 14) * 0.048f;
                    drones[idx].targetY = yPosChristmas - y * scale + (d / 14) * 0.048f;
                    drones[idx].targetZ = 0.0f;
                    drones[idx].r = 1.0f;
                    drones[idx].g = 0.0f;
                    drones[idx].b = 0.0f;
                    idx++;
                }
            }
        }
    }
    startX += 3.0f;

    for (int y = 0; y < 7; y++) {
        for (int x = 0; x < 4; x++) {
            if (letterS[y][x]) {
                for (int d = 0; d < dronesPerPixel && idx < NUM_DRONES; d++) {
                    drones[idx].targetX = startX + x * scale + (d % 14) * 0.048f;
                    drones[idx].targetY = yPosChristmas - y * scale + (d / 14) * 0.048f;
                    drones[idx].targetZ = 0.0f;
                    drones[idx].r = 0.0f;
                    drones[idx].g = 1.0f;
                    drones[idx].b = 0.6f;
                    idx++;
                }
            }
        }
    }
    startX += 3.5f;

    for (int y = 0; y < 7; y++) {
        for (int x = 0; x < 5; x++) {
            if (letterT[y][x]) {
                for (int d = 0; d < dronesPerPixel && idx < NUM_DRONES; d++) {
                    drones[idx].targetX = startX + x * scale + (d % 14) * 0.048f;
                    drones[idx].targetY = yPosChristmas - y * scale + (d / 14) * 0.048f;
                    drones[idx].targetZ = 0.0f;
                    drones[idx].r = 1.0f;
                    drones[idx].g = 1.0f;
                    drones[idx].b = 1.0f;
                    idx++;
                }
            }
        }
    }
    startX += 4.0f;

    for (int y = 0; y < 7; y++) {
        for (int x = 0; x < 5; x++) {
            if (letterM[y][x]) {
                for (int d = 0; d < dronesPerPixel && idx < NUM_DRONES; d++) {
                    drones[idx].targetX = startX + x * scale + (d % 14) * 0.048f;
                    drones[idx].targetY = yPosChristmas - y * scale + (d / 14) * 0.048f;
                    drones[idx].targetZ = 0.0f;
                    drones[idx].r = 1.0f;
                    drones[idx].g = 0.84f;
                    drones[idx].b = 0.0f;
                    idx++;
                }
            }
        }
    }
    startX += 4.0f;

    for (int y = 0; y < 7; y++) {
        for (int x = 0; x < 4; x++) {
            if (letterA[y][x]) {
                for (int d = 0; d < dronesPerPixel && idx < NUM_DRONES; d++) {
                    drones[idx].targetX = startX + x * scale + (d % 14) * 0.048f;
                    drones[idx].targetY = yPosChristmas - y * scale + (d / 14) * 0.048f;
                    drones[idx].targetZ = 0.0f;
                    drones[idx].r = 0.4f;
                    drones[idx].g = 1.0f;
                    drones[idx].b = 1.0f;
                    idx++;
                }
            }
        }
    }
    startX += 3.5f;

    for (int y = 0; y < 7; y++) {
        for (int x = 0; x < 4; x++) {
            if (letterS[y][x]) {
                for (int d = 0; d < dronesPerPixel && idx < NUM_DRONES; d++) {
                    drones[idx].targetX = startX + x * scale + (d % 14) * 0.048f;
                    drones[idx].targetY = yPosChristmas - y * scale + (d / 14) * 0.048f;
                    drones[idx].targetZ = 0.0f;
                    drones[idx].r = 1.0f;
                    drones[idx].g = 0.0f;
                    drones[idx].b = 1.0f;
                    idx++;
                }
            }
        }
    }

    while (idx < NUM_DRONES) {
        drones[idx].targetX = (rand() % 3000 - 1500) / 100.0f;
        drones[idx].targetY = (rand() % 1000) / 100.0f;
        drones[idx].targetZ = -3.0f;
        drones[idx].r = 1.0f;
        drones[idx].g = 1.0f;
        drones[idx].b = 1.0f;
        idx++;
    }
}

void createHopeStar() {
    float points[10][2];
    float outerR = 8.0f;
    float innerR = 3.2f;

    for (int i = 0; i < 5; i++) {
        float angle = (i * 72.0f - 90.0f) * 3.14159f / 180.0f;
        points[i * 2][0] = cos(angle) * outerR;
        points[i * 2][1] = sin(angle) * outerR;

        float innerAngle = (i * 72.0f + 36.0f - 90.0f) * 3.14159f / 180.0f;
        points[i * 2 + 1][0] = cos(innerAngle) * innerR;
        points[i * 2 + 1][1] = sin(innerAngle) * innerR;
    }

    int idx = 0;
    int dronesPerTri = NUM_DRONES / 5;

    for (int tri = 0; tri < 5; tri++) {
        int p1 = tri * 2;
        int p2 = (tri * 2 + 1) % 10;
        int p3 = (tri * 2 + 2) % 10;

        for (int i = 0; i < dronesPerTri; i++) {
            if (idx >= NUM_DRONES) break;

            float u = (rand() % 100) / 100.0f;
            float v = (rand() % 100) / 100.0f;
            if (u + v > 1.0f) { u = 1.0f - u; v = 1.0f - v; }

            float x = points[p1][0] * (1 - u - v) + points[p2][0] * u + points[p3][0] * v;
            float y = points[p1][1] * (1 - u - v) + points[p2][1] * u + points[p3][1] * v;

            drones[idx].targetX = x;
            drones[idx].targetY = y;
            drones[idx].targetZ = 0.0f;

            float dist = sqrt(x * x + y * y);
            if (dist < 3.0f) {
                drones[idx].r = 1.0f;
                drones[idx].g = 1.0f;
                drones[idx].b = 1.0f;
            }
            else {
                drones[idx].r = 1.0f;
                drones[idx].g = 0.84f;
                drones[idx].b = 0.0f;
            }
            idx++;
        }
    }
}

void createSnowExplosion() {
    for (int i = 0; i < NUM_DRONES; i++) {
        float theta = (i % 200) / 200.0f * 2.0f * 3.14159f;
        float phi = (i / 200) / 150.0f * 3.14159f;
        float r = 13.0f + (rand() % 100) / 25.0f;

        drones[i].targetX = r * sin(phi) * cos(theta);
        drones[i].targetY = r * cos(phi);
        drones[i].targetZ = r * sin(phi) * sin(theta);

        float angle = atan2(drones[i].targetY, drones[i].targetX);
        float hue = (angle + 3.14159f) / (2.0f * 3.14159f);

        if (hue < 0.17f) {
            drones[i].r = 1.0f;
            drones[i].g = hue * 6.0f;
            drones[i].b = 0.0f;
        }
        else if (hue < 0.33f) {
            drones[i].r = 1.0f - (hue - 0.17f) * 6.0f;
            drones[i].g = 1.0f;
            drones[i].b = 0.0f;
        }
        else if (hue < 0.5f) {
            drones[i].r = 0.0f;
            drones[i].g = 1.0f;
            drones[i].b = (hue - 0.33f) * 6.0f;
        }
        else if (hue < 0.67f) {
            drones[i].r = 0.0f;
            drones[i].g = 1.0f - (hue - 0.5f) * 6.0f;
            drones[i].b = 1.0f;
        }
        else if (hue < 0.83f) {
            drones[i].r = (hue - 0.67f) * 6.0f;
            drones[i].g = 0.0f;
            drones[i].b = 1.0f;
        }
        else {
            drones[i].r = 1.0f;
            drones[i].g = 0.0f;
            drones[i].b = 1.0f - (hue - 0.83f) * 6.0f;
        }

        if (i % 8 == 0) {
            drones[i].r = 1.0f;
            drones[i].g = 1.0f;
            drones[i].b = 1.0f;
        }
    }
}

void updateScene() {
    switch (currentScene) {
    case 0: createSnowflakePattern(); break;
    case 1: createChristmasTown(); break;
    case 2: createSantaSleigh(); break;
    case 3: createChristmasTree(); break;
    case 4: createSymbolParade(); break;
    case 5: createMerryChristmasText(); break;
    case 6: createHopeStar(); break;
    case 7: createSnowExplosion(); break;
    }
}

void updateDrones(float dt) {
    for (auto& drone : drones) {
        drone.x += (drone.targetX - drone.x) * drone.speed;
        drone.y += (drone.targetY - drone.y) * drone.speed;
        drone.z += (drone.targetZ - drone.z) * drone.speed;
    }
}

void drawDrone(const Drone& drone) {
    glPushMatrix();
    glTranslatef(drone.x, drone.y, drone.z);
    glColor3f(drone.r, drone.g, drone.b);
    glutSolidSphere(0.04, 4, 4);

    glColor4f(drone.r, drone.g, drone.b, 0.2f);
    glutSolidSphere(0.08, 3, 3);

    glPopMatrix();
}

void drawText(float x, float y, const char* text) {
    glColor3f(1.0f, 1.0f, 1.0f);
    glRasterPos2f(x, y);
    while (*text) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, (int)*text);
        text++;
    }
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0, 1.33, 0.1, 200.0);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    float camX = sin(cameraAngle) * cameraDistance;
    float camZ = cos(cameraAngle) * cameraDistance;
    gluLookAt(camX, cameraHeight, camZ, 0.0, 0.0, 0.0, 0.0, 1.0, 0.0);

    for (const auto& drone : drones) {
        drawDrone(drone);
    }

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, 800, 0, 600);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    char info[200];
    sprintf(info, "%s (%.1f/%.1f sec)", SCENE_NAMES[currentScene], sceneTime, SCENE_DURATIONS[currentScene]);
    drawText(10, 580, info);

    char camInfo[200];
    sprintf(camInfo, "Camera - Angle: %.0f deg, Height: %.1f, Distance: %.1f, Auto: %s | Drones: %d",
        cameraAngle * 180.0f / 3.14159f, cameraHeight, cameraDistance, autoRotate ? "ON" : "OFF", NUM_DRONES);
    drawText(10, 560, camInfo);

    glutSwapBuffers();
}

void timer(int value) {
    if (isPlaying) {
        float dt = 0.016f;
        sceneTime += dt;

        if (sceneTime >= SCENE_DURATIONS[currentScene]) {
            sceneTime = 0.0f;
            currentScene = (currentScene + 1) % 8;
            updateScene();
        }

        updateDrones(dt);

        if (autoRotate) {
            cameraAngle += 0.003f;
        }
    }

    glutPostRedisplay();
    glutTimerFunc(16, timer, 0);
}

void keyboard(unsigned char key, int x, int y) {
    switch (key) {
    case ' ':
        isPlaying = !isPlaying;
        break;
    case 'r':
    case 'R':
        currentScene = 0;
        sceneTime = 0.0f;
        updateScene();
        break;
    case 'n':
    case 'N':
        sceneTime = 0.0f;
        currentScene = (currentScene + 1) % 8;
        updateScene();
        break;
    case '+':
    case '=':
        cameraDistance = fmax(5.0f, cameraDistance - 1.0f);
        break;
    case '-':
    case '_':
        cameraDistance = fmin(80.0f, cameraDistance + 1.0f);
        break;
    case 'a':
    case 'A':
        autoRotate = !autoRotate;
        break;
    case 27:
        exit(0);
        break;
    }
}

void specialKeys(int key, int x, int y) {
    switch (key) {
    case GLUT_KEY_LEFT:
        cameraAngle -= 0.1f;
        break;
    case GLUT_KEY_RIGHT:
        cameraAngle += 0.1f;
        break;
    case GLUT_KEY_UP:
        cameraHeight = fmin(50.0f, cameraHeight + 0.5f);
        break;
    case GLUT_KEY_DOWN:
        cameraHeight = fmax(-20.0f, cameraHeight - 0.5f);
        break;
    }
}

void init() {
    glEnable(GL_DEPTH_TEST);
    glClearColor(0.02f, 0.02f, 0.10f, 1.0f);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glPointSize(2.0f);

    srand((unsigned int)time(NULL));
    initDrones();
    updateScene();
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(1280, 960);
    glutCreateWindow("Christmas Drone Show - 30,000 Drones");

    init();

    glutDisplayFunc(display);
    glutKeyboardFunc(keyboard);
    glutSpecialFunc(specialKeys);
    glutTimerFunc(0, timer, 0);

    printf("========== Christmas Drone Show - 30,000 Drones ==========\n");
    printf("SPACE       : Play/Pause\n");
    printf("N           : Next Scene\n");
    printf("R           : Reset\n");
    printf("\n[Camera Controls]\n");
    printf("Arrow LEFT  : Rotate Camera Left\n");
    printf("Arrow RIGHT : Rotate Camera Right\n");
    printf("Arrow UP    : Move Camera Up\n");
    printf("Arrow DOWN  : Move Camera Down\n");
    printf("+/=         : Zoom In\n");
    printf("-/_         : Zoom Out\n");
    printf("A           : Toggle Auto Rotation\n");
    printf("\nESC         : Exit\n");
    printf("==========================================================\n");

    glutMainLoop();
    return 0;
}