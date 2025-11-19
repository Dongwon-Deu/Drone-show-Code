#include <iostream>
#include <vector>
#include <cmath>
#include <cstdlib> 
#include <ctime>   

// M_PI 상수를 사용하기 위해 추가
#define _USE_MATH_DEFINES

// GLUT 헤더 (사용하는 환경에 맞게 조정 필요)
#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif

// --- 전역 상수 및 구조체 ---

const int NUM_DRONES = 400;     // 드론의 총 개수 정의

struct Vec3 {
    float x, y, z;
};

struct Drone {
    Vec3 position;        // 드론 현재 위치
    Vec3 target;          // 목표 위치 (트리의 한 지점)
    Vec3 velocity;        // 속도 (단순 이동만 구현)
    Vec3 color;           // 드론의 색상
    float size;           // 드론 모델의 크기
};

std::vector<Drone> drones;

// --- 함수 선언 ---
void createChristmasTreeTargets();
void initializeDrones();
void drawDrone(const Drone& d);
void display();
void updateDrones(float deltaTime);
void timer(int value);
void reshape(int w, int h);


// --- 함수 정의: 크리스마스 트리 목표 설정 (수정됨) ---

void createChristmasTreeTargets() {

    // 트리 높이와 모양 설정 상수 (3D 형태를 강조하도록 조정됨)
    const float BASE_RADIUS = 20.0f;     // 바닥 반지름 축소
    const float HEIGHT_INCREMENT = 4.0f; // 층 높이 증가
    const float VERTICAL_OFFSET = 5.0f; // 지면에서 시작하는 높이
    const float RADIUS_DECREMENT = 3.0f; // 반지름 감소율 증가 (원뿔 형태 강조)
    const float CROWD_FACTOR = 0.8f;     // 밀집도 증가

    int droneIndex = 0;
    float currentY = VERTICAL_OFFSET;
    int layer = 0;

    while (droneIndex < NUM_DRONES) {

        float radius = BASE_RADIUS - (float)layer * RADIUS_DECREMENT;
        if (radius < 2.0f) radius = 2.0f;

        // 현재 층에 배치할 드론의 수 계산
        int dronesInLayer = (int)(2.0f * 3.14f * radius * CROWD_FACTOR);

        if (dronesInLayer < 1 || droneIndex + dronesInLayer > NUM_DRONES) {
            dronesInLayer = NUM_DRONES - droneIndex;
        }

        // 현재 층에 드론 배치
        for (int i = 0; i < dronesInLayer; ++i) {
            if (droneIndex >= NUM_DRONES) break;

            float angle = 2.0f * 3.14f * ((float)i / dronesInLayer);

            float x = radius * cos(angle);
            float z = radius * sin(angle);

            drones[droneIndex].target = { x, currentY, z };

            // 색상 설정: 초록색 계열로 통일
            float colorFactor = (float)layer / 6.0f;
            drones[droneIndex].color = { 0.1f, 0.5f + colorFactor * 0.5f, 0.1f };

            droneIndex++;
        }

        if (droneIndex >= NUM_DRONES) break;

        currentY += HEIGHT_INCREMENT;
        layer++;
    }

    // 꼭대기 별 설정
    if (NUM_DRONES > 0) {
        int topDroneIndex = NUM_DRONES - 1;
        drones[topDroneIndex].color = { 1.0f, 0.9f, 0.1f };
        drones[topDroneIndex].size = 0.8f;
    }
}


// --- 함수 정의: 초기화 ---

void initializeDrones() {
    srand(time(0));

    drones.clear();
    for (int i = 0; i < NUM_DRONES; ++i) {
        Drone d;

        // 초기 위치 설정: 넓은 범위에 무작위 배치
        d.position = {
            (float)(rand() % 100 - 50),
            (float)(rand() % 30) + 10.0f,
            (float)(rand() % 100 - 50)
        };

        d.target = d.position;
        d.velocity = { 0.0f, 0.0f, 0.0f };
        d.color = { 0.5f, 0.5f, 0.5f };
        d.size = 0.5f;

        drones.push_back(d);
    }

    // 목표 위치를 크리스마스 트리 모양으로 설정
    createChristmasTreeTargets();
}


// --- 함수 정의: 렌더링 ---

void drawDrone(const Drone& d) {
    glColor3f(d.color.x, d.color.y, d.color.z);

    glPushMatrix();
    glTranslatef(d.position.x, d.position.y, d.position.z);

    // 단순한 구체로 드론을 표현 (GLUT 함수 사용)
    glutSolidSphere(d.size, 10, 10);

    glPopMatrix();
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();

    // 뷰포트 설정 (카메라 위치 및 방향 수정됨: 더 위에서 트리를 내려다봄)
    gluLookAt(0.0, 50.0, 80.0,
        0.0, 20.0, 0.0,  // 트리의 중심 높이를 바라봄
        0.0, 1.0, 0.0);

    for (const auto& d : drones) {
        drawDrone(d);
    }

    glutSwapBuffers();
}


// --- 함수 정의: 애니메이션 및 타이머 ---

void updateDrones(float deltaTime) {
    for (auto& d : drones) {

        Vec3 direction = {
            d.target.x - d.position.x,
            d.target.y - d.position.y,
            d.target.z - d.position.z
        };

        float distance = sqrt(direction.x * direction.x + direction.y * direction.y + direction.z * direction.z);

        const float MAX_SPEED = 10.0f;
        const float ARRIVAL_THRESHOLD = 0.5f;

        if (distance > ARRIVAL_THRESHOLD) {
            direction.x /= distance;
            direction.y /= distance;
            direction.z /= distance;

            d.position.x += direction.x * MAX_SPEED * deltaTime;
            d.position.y += direction.y * MAX_SPEED * deltaTime;
            d.position.z += direction.z * MAX_SPEED * deltaTime;
        }
        else {
            // 목표에 도달하면 색상 깜빡임 효과 적용
            if ((int)(glutGet(GLUT_ELAPSED_TIME) / 200) % 2 == 0) {
                d.color.x += 0.05f;
                if (d.color.x > 1.0f) d.color.x = 1.0f;
            }
            else {
                d.color.x -= 0.05f;
                if (d.color.x < 0.1f) d.color.x = 0.1f;
            }
        }
    }

    glutPostRedisplay();
}

void timer(int value) {
    const float FRAME_RATE_MS = 1000.0f / 60.0f;
    const float deltaTime = 1.0f / 60.0f;

    updateDrones(deltaTime);

    glutTimerFunc(FRAME_RATE_MS, timer, 0);
}

void reshape(int w, int h) {
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(60.0, (GLdouble)w / (GLdouble)h, 1.0, 1000.0);
    glMatrixMode(GL_MODELVIEW);
}


// --- 메인 함수 ---

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(800, 600);
    glutCreateWindow("OpenGL Drone Show: Christmas Tree (100 Drones)");

    initializeDrones();

    // OpenGL 초기 상태 설정
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_COLOR_MATERIAL);
    glClearColor(0.0f, 0.0f, 0.05f, 1.0f);

    // 콜백 함수 등록
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutTimerFunc(0, timer, 0);

    glutMainLoop();

    return 0;
}