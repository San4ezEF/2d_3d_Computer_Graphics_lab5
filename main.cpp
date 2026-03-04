#include <iostream>
#include <vector>
#include <fstream>
#include <sstream>
#include <string>

#ifdef _WIN32
#include <windows.h>
#endif

#include <GL/glut.h>

using namespace std;

struct Vector3 { float x, y, z; };
struct Face { 
    int v[3]; 
    int vn[3]; 
};

vector<Vector3> vertices;
vector<Vector3> normals;
vector<Face> faces;
float angleY = 0.0f;

bool loadOBJ(const string& path) {
    ifstream file(path);
    if (!file.is_open()) return false;

    string line;
    while (getline(file, line)) {
        stringstream ss(line);
        string prefix;
        ss >> prefix;

        if (prefix == "v") {
            Vector3 v;
            ss >> v.x >> v.y >> v.z;
            vertices.push_back(v);
        } else if (prefix == "vn") {
            Vector3 vn;
            ss >> vn.x >> vn.y >> vn.z;
            normals.push_back(vn);
        } else if (prefix == "f") {
            Face f;
            for (int i = 0; i < 3; i++) {
                string segment;
                ss >> segment;
                
                size_t firstSlash = segment.find('/');
                size_t lastSlash = segment.find_last_of('/');
                
                f.v[i] = stoi(segment.substr(0, firstSlash)) - 1;
                f.vn[i] = stoi(segment.substr(lastSlash + 1)) - 1;
            }
            faces.push_back(f);
        }
    }
    return true;
}

void initLighting() {
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);

    GLfloat lightPos[] = { 2.0f, 4.0f, 3.0f, 1.0f };
    GLfloat amb[] = { 0.2f, 0.2f, 0.2f, 1.0f };
    GLfloat diff[] = { 1.0f, 1.0f, 1.0f, 1.0f };
    GLfloat spec[] = { 1.0f, 1.0f, 1.0f, 1.0f };

    glLightfv(GL_LIGHT0, GL_POSITION, lightPos);
    glLightfv(GL_LIGHT0, GL_AMBIENT, amb);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, diff);
    glLightfv(GL_LIGHT0, GL_SPECULAR, spec);

    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT, GL_AMBIENT_AND_DIFFUSE);

    GLfloat matSpec[] = { 1.0f, 1.0f, 1.0f, 1.0f };
    GLfloat matShine[] = { 50.0f };
    glMaterialfv(GL_FRONT, GL_SPECULAR, matSpec);
    glMaterialfv(GL_FRONT, GL_SHININESS, matShine);
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();

    gluLookAt(0, 2, 4, 0, 0, 0, 0, 1, 0);
    glRotatef(angleY, 0.0f, 1.0f, 0.0f);

    glColor3f(1.0f, 0.8f, 0.2f);

    glBegin(GL_TRIANGLES);
    for (const auto& face : faces) {
        for (int i = 0; i < 3; i++) {
            if (face.vn[i] >= 0 && (size_t)face.vn[i] < normals.size()) {
                Vector3 n = normals[face.vn[i]];
                glNormal3f(n.x, n.y, n.z);
            }
            Vector3 v = vertices[face.v[i]];
            glVertex3f(v.x, v.y, v.z);
        }
    }
    glEnd();

    glutSwapBuffers();
}

void timer(int) {
    angleY += 1.0f;
    if (angleY > 360) angleY -= 360;
    glutPostRedisplay();
    glutTimerFunc(16, timer, 0);
}

void reshape(int w, int h) {
    if (h == 0) h = 1;
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0f, (float)w / h, 0.1f, 100.0f);
    glMatrixMode(GL_MODELVIEW);
}

int main(int argc, char** argv) {
    // Пытаемся загрузить модель из разных путей
    if (!loadOBJ("model.obj") && !loadOBJ("../models/model.obj")) {
        cerr << "Error: model.obj not found!" << endl;
        return -1;
    }

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(1024, 768);
    glutCreateWindow("Lab 5: Phong Lighting Viewer");

    initLighting();

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutTimerFunc(0, timer, 0);

    glutMainLoop();
    return 0;
}