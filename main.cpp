
#define GL_SILENCE_DEPRECATION
#include <iostream>
#include <math.h>
#include <GLUT/glut.h>

GLfloat angle = 0;

void display_310()
{
    glClearColor(0.1, 0.1, 0.1, 1);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    // camera
    gluLookAt(0, 0, 5,
              0, 0, 0,
              0, 1, 0);

    glColor3f(0.6, 0.2, 0.8);   // بنفسجي

    // الكرة بتلف
    glPushMatrix();
    {
        glRotatef(angle, 0, 1, 0);        // لف حوالين محور Y
        glRotatef(angle * 0.5, 1, 0, 0);  // ولف خفيف حوالين X

        // كذا كرة بزوايا مختلفة عشان شكل الشبكة الكثيف زي الصورة
        for (int i = 0; i < 6; i++)
        {
            glPushMatrix();
            glRotatef(i * 15, 0, 0, 1);
            glutWireSphere(1.5, 30, 30);
            glPopMatrix();
        }
    }
    glPopMatrix();

    glutSwapBuffers();
}

void timer(int value)
{
    angle += 2;
    if (angle >= 360) angle -= 360;

    glutPostRedisplay();          // اعمل redraw
    glutTimerFunc(16, timer, 0);  // ~60 frame/sec
}

void reshape(int w, int h)
{
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45, (double)w / h, 1, 100);
    glMatrixMode(GL_MODELVIEW);
}

int main(int argc, char **argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowPosition(100, 100);
    glutInitWindowSize(600, 400);
    glutCreateWindow("Opengl");
    glEnable(GL_DEPTH_TEST);

    glutDisplayFunc(display_310);
    glutReshapeFunc(reshape);
    glutTimerFunc(0, timer, 0);   // ابدأ الـ timer

    glutMainLoop();
    return 0;
}
