#include <iostream>
#include <GL/glut.h>
#include <cmath>

// SOLUSI PASTI: DEFINISIKAN M_PI SECARA MANUAL
const float M_PI = 3.14159265f;

// Variabel untuk Transformasi
float tx = 0.0f;
float ty = 0.0f;
float rotation_angle = 0.0f;
float scale_factor = 0.5f;

// Fungsi untuk menggambar sebuah persegi panjang
void draw_rect(float x, float y, float width, float height) {
    glBegin(GL_QUADS);
    glVertex2f(x, y);
    glVertex2f(x + width, y);
    glVertex2f(x + width, y + height);
    glVertex2f(x, y + height);
    glEnd();
}

// Fungsi untuk menggambar teks raster (bitmap font)
void draw_text(float x, float y, const char* text) {
    glRasterPos2f(x, y);
    for (const char* c = text; *c != '\0'; c++) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, *c);
    }
}

// Fungsi utama untuk menggambar seluruh objek Graha Unesa
void draw_graha_unesa() {
    // 1. Badan Utama Gedung (Abu-abu)
    glColor3f(0.8f, 0.8f, 0.8f);
    glBegin(GL_POLYGON);
    glVertex2f(-180.0f, -80.0f);
    glVertex2f(-180.0f, 50.0f);
    glVertex2f(-150.0f, 80.0f);
    glVertex2f(-70.0f, 90.0f);
    glVertex2f(70.0f, 90.0f);
    glVertex2f(150.0f, 80.0f);
    glVertex2f(180.0f, 50.0f);
    glVertex2f(180.0f, -80.0f);
    glEnd();

    // 2. Atap Kubah/Mahkota (Abu-abu lebih gelap)
    const float ATAP_CENTER_Y = 85.0f;
    glColor3f(0.6f, 0.6f, 0.6f); // Warna abu-abu gelap
    glBegin(GL_TRIANGLE_FAN);

    int num_segments_ATAP = 50;
    float ATAP_radius_x = 100.0f;
    float ATAP_radius_y = 20.0f; 

    glVertex2f(0.0f, ATAP_CENTER_Y); 

    for (int i = 0; i <= num_segments_ATAP; i++) {
        float angle = M_PI - (M_PI * i / num_segments_ATAP);
        glVertex2f(ATAP_radius_x * cos(angle),
            ATAP_CENTER_Y + ATAP_radius_y * sin(angle));
    }
    glEnd();


    // 3. Pilar & Struktur Samping (Abu-abu)
    draw_rect(-170.0f, -80.0f, 10.0f, 135.0f);
    draw_rect(-145.0f, -80.0f, 10.0f, 150.0f);
    draw_rect(160.0f, -80.0f, 10.0f, 135.0f);
    draw_rect(135.0f, -80.0f, 10.0f, 150.0f); 

    // 4. Bagian Biru (Jendela/Dinding Kaca)
    glColor3f(0.1f, 0.6f, 0.9f);
    draw_rect(-130.0f, 10.0f, 95.0f, 40.0f);
    draw_rect(-130.0f, -20.0f, 95.0f, 20.0f);
    draw_rect(-130.0f, -50.0f, 95.0f, 20.0f);
    draw_rect(35.0f, 10.0f, 95.0f, 40.0f);
    draw_rect(35.0f, -20.0f, 95.0f, 20.0f);
    draw_rect(35.0f, -50.0f, 95.0f, 20.0f);
    draw_rect(-15.0f, 25.0f, 30.0f, 20.0f);
    draw_rect(-15.0f, 0.0f, 30.0f, 20.0f);
    draw_rect(-15.0f, -25.0f, 30.0f, 20.0f);
    draw_rect(-160.0f, -80.0f, 10.0f, 125.0f);
    draw_rect(150.0f, -80.0f, 10.0f, 125.0f);
    draw_rect(-27.0f, -80.0f, 10.0f, 125.0f);
    draw_rect(17.0f, -80.0f, 10.0f, 125.0f);

    // 5. Bagian bawah jendela (abu-abu gelap)
    glColor3f(0.5f, 0.5f, 0.5f);
    draw_rect(-130.0f, -80.0f, 95.0f, 5.0f);
    draw_rect(-130.0f, -70.0f, 95.0f, 10.0f);
    draw_rect(35.0f, -80.0f, 95.0f, 5.0f);
    draw_rect(35.0f, -70.0f, 95.0f, 10.0f);

    // 6. Pilar Oranye
    glColor3f(1.0f, 0.6f, 0.2f);
    draw_rect(-100.0f, -80.0f, 10.0f, 90.0f);
    draw_rect(-60.0f, -80.0f, 10.0f, 90.0f);
    draw_rect(50.0f, -80.0f, 10.0f, 90.0f);
    draw_rect(90.0f, -80.0f, 10.0f, 90.0f);
    draw_rect(-100.0f, 50.0f, 10.0f, 5.0f);
    draw_rect(-60.0f, 50.0f, 10.0f, 5.0f);
    draw_rect(50.0f, 50.0f, 10.0f, 5.0f);
    draw_rect(90.0f, 50.0f, 10.0f, 5.0f);
    
    // 7. Detail Tambahan (Garis Coklat di Atas Jendela)
    glColor3f(0.5f, 0.3f, 0.1f);
    draw_rect(-130.0f, 55.0f, 95.0f, 5.0f);
    draw_rect(35.0f, 55.0f, 95.0f, 5.0f);

    // 8. Tangga (Abu-abu gelap)
    glColor3f(0.5f, 0.5f, 0.5f);
    draw_rect(-30.0f, -95.0f, 60.0f, 15.0f);
    draw_rect(-20.0f, -110.0f, 40.0f, 15.0f);

    // 9. Pintu di tengah bawah gedung (Hitam)
    glColor3f(0.1f, 0.1f, 0.1f);
    draw_rect(-15.0f, -80.0f, 30.0f, 50.0f);
    glColor3f(0.3f, 0.3f, 0.3f);
    draw_rect(-2.0f, -80.0f, 2.0f, 50.0f);
  

    // 10. Tulisan "Graha Unesa" di atas atap (Putih)
    glColor3f(1.0f, 1.0f, 1.0f);
    draw_text(-55.0f, 87.0f, "GRAHA UNESA");
}

// Fungsi untuk menampilkan semuanya ke layar
void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();
    gluLookAt(0.0f, 0.0f, 300.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f);

    glTranslatef(tx, ty, 0.0f);
    glRotatef(rotation_angle, 0.0f, 0.0f, 1.0f);
    glScalef(scale_factor, scale_factor, 1.0f);

    draw_graha_unesa();
    glutSwapBuffers();
}

// Fungsi untuk menangani input keyboard (tombol biasa)
void keyboard_input(unsigned char key, int x, int y) {
    switch (key) {
    case 'd': // Tombol 'd' untuk putar kanan
        rotation_angle -= 5.0f;
        break;
    case 'a': // Tombol 'a' untuk putar kiri
        rotation_angle += 5.0f;
        break;
    case '+':
        scale_factor += 0.05f;
        break;
    case '-':
        if (scale_factor > 0.1f) { scale_factor -= 0.05f; }
        break;
    case 'x': // Tombol 'x' untuk reset
        tx = 0.0f;
        ty = 0.0f;
        rotation_angle = 0.0f;
        scale_factor = 0.5f;
        break;
    case 27:
        exit(0);
        break;
    }
    glutPostRedisplay();
}

// Fungsi untuk menangani input tombol panah (special keys)
void special_keys(int key, int x, int y) {
    switch (key) {
    case GLUT_KEY_UP: ty += 5.0f; break;
    case GLUT_KEY_DOWN: ty -= 5.0f; break;
    case GLUT_KEY_LEFT: tx -= 5.0f; break;
    case GLUT_KEY_RIGHT: tx += 5.0f; break;
    }
    glutPostRedisplay();
}

// Main Program
int main(int argc, char** argv) {

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_RGBA | GLUT_DOUBLE | GLUT_DEPTH);
    glutInitWindowSize(800, 600);
    glutInitWindowPosition(100, 100);
    glutCreateWindow("Grafika Komputer Graha Unesa");

    glutDisplayFunc(display);
    glutIdleFunc(display);
    glutKeyboardFunc(keyboard_input);
    glutSpecialFunc(special_keys);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0, (800.0 / 600.0), 0.1, 500.0);
    glMatrixMode(GL_MODELVIEW);

    glutMainLoop();
    return 0;
}