// Terra ao redor do Sol - OpenGL 3D sem iluminacao
// Espaco: pausa | R: reinicia | Esc: sai :)
// Modelo ilustrativo: tamanhos e velocidades fora de escala.

#include <GL/freeglut.h>
#include <cmath>
#include <cstdlib>

const float PI = 3.14159265f;
float angulo = 0;
float rotacao = 0;
bool pausado = false;
int tempoAnterior = 0;

void desenharSol() {
    glColor3f(1.0f, 0.8f, 0.0f);
    glutSolidSphere(1.0, 24, 16);

    // As linhas ajudam a mostrar o volume sem usar luz.
    glColor3f(0.8f, 0.4f, 0.0f);
    glutWireSphere(1.005, 16, 10);
}

void desenharTerra() {
    glColor3f(0.1f, 0.5f, 1.0f);
    glutSolidSphere(0.4, 24, 16);
    glColor3f(0.05f, 0.15f, 0.4f);
    glutWireSphere(0.405, 16, 10);
}

void desenharOrbita() {
    glColor3f(0.5f, 0.5f, 0.5f);
    glBegin(GL_LINE_LOOP);
    for (int i = 0; i < 120; i++) {
        float a = 2 * PI * i / 120;
        glVertex3f(4 * std::cos(a), 0, 4 * std::sin(a));
    }
    glEnd();
}

void desenhar() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    // Camera acima e a frente da cena, olhando para o Sol.
    gluLookAt(0, 7, 11, 0, 0, 0, 0, 1, 0);

    desenharOrbita();
    desenharSol();

    glPushMatrix();
    glRotatef(angulo, 0, 1, 0);  // Movimento ao redor do Sol.
    glTranslatef(4, 0, 0);      // Distancia entre a Terra e o Sol.
    glRotatef(-angulo, 0, 1, 0); // Separa a rotacao propria da orbita.
    glRotatef(rotacao, 0, 1, 0);
    glRotatef(-90, 1, 0, 0);    // Coloca os polos da esfera no eixo Y.
    desenharTerra();
    glPopMatrix();

    glutSwapBuffers();
}

void redimensionar(int largura, int altura) {
    if (altura < 1) altura = 1;
    if (largura < 1) largura = 1;
    glViewport(0, 0, largura, altura);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    float proporcao = (float)largura / altura;
    // Aumenta o campo de visao em janelas estreitas para caber a orbita.
    float campo = 45;
    if (proporcao < 1)
        campo = 2 * std::atan(std::tan(PI / 8) / proporcao) * 180 / PI;
    gluPerspective(campo, proporcao, 1, 50);
    glMatrixMode(GL_MODELVIEW);
}

void atualizar(int) {
    int agora = glutGet(GLUT_ELAPSED_TIME);
    float segundos = (agora - tempoAnterior) / 1000.0f;
    tempoAnterior = agora;

    if (!pausado) {
        angulo = std::fmod(angulo + 25 * segundos, 360.0f);
        rotacao = std::fmod(rotacao + 90 * segundos, 360.0f);
    }
    glutPostRedisplay();
    glutTimerFunc(16, atualizar, 0);
}

void teclado(unsigned char tecla, int, int) {
    if (tecla == 27) std::exit(0);
    if (tecla == ' ') pausado = !pausado;
    if (tecla == 'r' || tecla == 'R') {
        angulo = 0;
        rotacao = 0;
    }
    tempoAnterior = glutGet(GLUT_ELAPSED_TIME);
    glutPostRedisplay();
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(800, 650);
    glutCreateWindow("Terra e Sol 3D | Espaco: pausa | R: reinicia | Esc: sai");

    glClearColor(0.02f, 0.02f, 0.06f, 1);
    glEnable(GL_DEPTH_TEST); // Esconde as partes que ficam atras.
    glDisable(GL_LIGHTING);

    glutDisplayFunc(desenhar);
    glutReshapeFunc(redimensionar);
    glutKeyboardFunc(teclado);
    tempoAnterior = glutGet(GLUT_ELAPSED_TIME);
    glutTimerFunc(16, atualizar, 0);
    glutMainLoop();
    return 0;
}
