#include "glut.h"
#include <math.h>

// --- HÀM VẼ TRỤC TỌA ĐỘ ---
void DrawCoordinate() {
    glDisable(GL_LIGHTING);
    glLineWidth(2.0);
    glBegin(GL_LINES);
    glColor3f(1.0, 0.0, 0.0); glVertex3f(0.0, 0.0, 0.0); glVertex3f(10.0, 0.0, 0.0);
    glColor3f(0.0, 1.0, 0.0); glVertex3f(0.0, 0.0, 0.0); glVertex3f(0.0, 10.0, 0.0);
    glColor3f(0.0, 0.0, 1.0); glVertex3f(0.0, 0.0, 0.0); glVertex3f(0.0, 0.0, 10.0);
    glEnd();
    glEnable(GL_LIGHTING);
}

// --- VẼ MẶT PHẲNG ĐẰNG SAU MÀU GHI (XÁM TRUNG TÍNH) ---
void drawBackWall() {
    glDisable(GL_LIGHTING);
    // Màu ghi xám (Gray) - RGB bằng nhau tạo ra màu xám
    glColor3f(0.45f, 0.45f, 0.45f);
    glBegin(GL_QUADS);
    glVertex3f(-40.0, -25.0, -5.0);
    glVertex3f(40.0, -25.0, -5.0);
    glVertex3f(40.0, 40.0, -5.0);
    glVertex3f(-40.0, 40.0, -5.0);
    glEnd();
    glEnable(GL_LIGHTING);
}

void Display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    // Đặt camera quan sát
    gluLookAt(12.0, 10.0, 22.0, 0.0, 0.0, 0.0, 0.0, 1.0, 0.0);

    drawBackWall();
    DrawCoordinate();

    // --- THIẾT LẬP VẬT LIỆU ẤM MÀU CAM SIÊU BÓNG (ORANGE CHROME) ---
    GLfloat mat_ambient[] = { 0.5f, 0.2f, 0.0f, 1.0f };   // Cam sẫm ở vùng tối
    GLfloat mat_diffuse[] = { 1.0f, 0.5f, 0.0f, 1.0f };   // Cam rực rỡ
    GLfloat mat_specular[] = { 1.0f, 1.0f, 1.0f, 1.0f };  // Phản chiếu trắng cực mạnh
    GLfloat mat_shininess = 128.0f;                      // Độ bóng nhẫy tối đa

    glMaterialfv(GL_FRONT, GL_AMBIENT, mat_ambient);
    glMaterialfv(GL_FRONT, GL_DIFFUSE, mat_diffuse);
    glMaterialfv(GL_FRONT, GL_SPECULAR, mat_specular);
    glMaterialf(GL_FRONT, GL_SHININESS, mat_shininess);

    glutSolidTeapot(4.5);

    glutSwapBuffers();
}

void ReShape(int width, int height) {
    if (height == 0) height = 1;
    glViewport(0, 0, width, height);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0, (float)width / height, 1.0, 200.0);
}

void Init() {
    glClearColor(0.1, 0.1, 0.1, 1.0); // Nền xám đen
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_NORMALIZE);

    // --- NGUỒN SÁNG CƯỜNG ĐỘ CỰC MẠNH ---
    GLfloat light_pos[] = { 15.0, 20.0, 15.0, 1.0 };
    GLfloat light_diffuse[] = { 2.5, 2.5, 2.5, 1.0 };
    GLfloat light_specular[] = { 3.5, 3.5, 3.5, 1.0 }; // Specular cao để tạo điểm chói lòa

    glLightfv(GL_LIGHT0, GL_POSITION, light_pos);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, light_diffuse);
    glLightfv(GL_LIGHT0, GL_SPECULAR, light_specular);
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(1100, 800);
    glutCreateWindow("Orange Teapot on Gray Wall - High Intensity");

    Init();
    glutReshapeFunc(ReShape);
    glutDisplayFunc(Display);
    glutMainLoop();
    return 0;
}