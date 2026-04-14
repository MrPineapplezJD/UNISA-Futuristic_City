#include <GL/freeglut.h> // Graphics header
#include <cstdlib>       // rand()
#include <cmath>      

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"   // Image loading

#ifndef M_PI
#define M_PI 3.14159265358979323846 // Define M_PI
#endif 

// texture Mapping
GLuint buildingTexture;
GLuint envTexture;
GLuint skyScraperTexture;

const int gridSize = 5;
float buildingHeights[gridSize][gridSize];

// Window dimensions and center
const int windowWidth = 800;
const int windowHeight = 600;
const int centerX = windowWidth / 2;
const int centerY = windowHeight / 2;

// Camera Position & Orientation
float camX = 0.0f, camY = 55.0f, camZ = 0.0f; // Camera position
float camYaw = -90.0f, camPitch = -90.0f; // Camera orientation angles
float camSpeed = 0.5f; // Camera movement speed
float mouseSensitivity = 0.1f; // Mouse sensitivity

float yawSensitivity = 0.5f; // Yaw sensitivity
float pitchSensitivity = 0.1f; // Pitch sensitivity

int lastMouseX = 400, lastMouseY = 300; // Last mouse position
bool firstMouse = true; // First mouse movement flag

float dirX = 0.0f, dirY = 0.0f, dirZ = -1.0f; // Camera direction vector

// Animation toggles
bool carsMoving = true;
bool drone1Moving = true;
bool drone2Moving = true;

// Lighting Toggles
bool isDay = true;

void drawFlyingCars();
void drawDrones();
void setDirectionalLight(bool isDay);
void setCarSpotlights();
void setDronelights();

struct Car {
    float height;
    float speed;
    float scale;
    float r, g, b;
    float corner[4][2]; // Square path (x, z coordinates)
	float time = 0.0f; // Animation time
};

Car cars[5] = {
    // Orange
    { 7.0f, 0.002f, 1.1f, 1.0f, 0.3f, 0.1f, { { -13, 13 }, { 13, 13 }, { 13, -13 }, { -13, -13 } } },
    // Green 
    { 7.0f, 0.002f, 1.1f, 0.2f, 1.0f, 0.6f, { { -15, -15 }, { 15, -15 }, { 15, 15 }, { -15, 15 } } },
    // Blue
    { 5.5f, 0.002f, 1.3f, 0.1f, 0.6f, 1.0f, { { -7, -7 }, { 7, -7 }, { 7, 7 }, { -7, 7 } } },
    // White 
    { 6.0f, 0.0025f, 1.2f, 1.0f, 1.0f, 1.0f, { { -4, 4 }, { 4, 4 }, { 4, -4 }, { -4, -4 } } },
    // Yellow
    { 8.0f, 0.002f, 1.0f, 0.9f, 0.9f, 0.2f, { { -23, -23 }, { 23, -23 }, { 23, 23 }, { -23, 23 } } }
};

struct Drone {
    float x0, z0;     // Anchor position 
    float radius;     
    float height;     
    float speed;      
    float offset;     
    float r, g, b;    
    bool active;      // Toggle
	float time = 0.0f; // Animation time
};

Drone drones[4] = {
    { -5.0f,  -5.0f, 6.0f, 14.0f, 0.0055f, 0.0f, 1.0f, 0.3f, 0.3f, true },
    {  5.0f,  -5.0f, 7.0f, 14.5f, 0.005f, 1.5f, 0.3f, 1.0f, 0.3f, true },
    { -5.0f,   5.0f, 6.8f, 13.8f, 0.007f, 3.0f, 0.3f, 0.6f, 1.0f, true },
    {  5.0f,   5.0f, 7.2f, 15.1f, 0.006f, 4.5f, 1.0f, 1.0f, 0.3f, true }
};


void updateCameraDirection() {
	float radYaw = camYaw * M_PI / 180.0f;
    float radPitch = camPitch * M_PI / 180.0f;
    
	dirX = cos(radPitch) * sin(radYaw);
    dirY = sin(radPitch);
    dirZ = -cos(radPitch) * cos(radYaw);

	// Normalize direction vector
    float length = sqrt(dirX * dirX + dirY * dirY + dirZ * dirZ);
    if (length > 0.0f) {
        dirX /= length;
        dirY /= length;
        dirZ /= length;
	}
}

void handleKeyboard(unsigned char key, int, int) {
    float step = camSpeed;

	// strafe direction vectors
	float rightX = dirZ; // Right vector X
	float rightZ = -dirX; // Right vector Z

	// Normalize right vector
	float length = sqrt(rightX * rightX + rightZ * rightZ);
	rightX /= length;
	rightZ /= length;

    switch (key) {
    case 'w':
    case 'W':
        camX += dirX * step;
        camY += dirY * step;
        camZ += dirZ * step;
        break;
    case 's':
    case 'S':
        camX -= dirX * step;
        camY -= dirY * step;
        camZ -= dirZ * step;
        break;
    case 'a':
    case 'A': 
        camX += rightX * step;
        camZ += rightZ * step;
        break;    
    case 'd':
    case 'D': 
        camX -= rightX * step;
        camZ -= rightZ * step;
        break;
    case 'c':
    case 'C':
        carsMoving = !carsMoving;
        break;
    case '1':
        drones[0].active = !drones[0].active;
        break;
    case '2':
        drones[1].active = !drones[1].active;
        break;
    case '3':
        drones[2].active = !drones[2].active;
        break;
    case '4':
        drones[3].active = !drones[3].active;
        break;

	case 'n':
	case 'N':
        isDay = !isDay;
        printf("Drone Lights are active\n");
        break;
    case 27: // ESC
        exit(0);
    }

    glutPostRedisplay();
}

void handleMouseMotion(int x, int y) {
    if (firstMouse) {
        lastMouseX = centerX;
        lastMouseY = centerY;
        firstMouse = false;
		glutWarpPointer(centerX, centerY); // Center mouse pointer
		return; // Skip first mouse movement
    }

    int xOffset = x - lastMouseX;
	int yOffset = lastMouseY - y;

    camYaw += xOffset * yawSensitivity;
    camPitch += yOffset * pitchSensitivity;

	// Clamp pitch 
    if (camPitch > 89.0f) camPitch = 89.0f;
    if (camPitch < -89.0f) camPitch = -89.0f;

    updateCameraDirection();
    glutPostRedisplay();

	// Re-Centre Mouse Pointer
	glutWarpPointer(centerX, centerY);
}

void reshape(int w, int h) {
    if (h == 0) h = 1;
    float aspect = (float)w / h;
    glViewport(0, 0, w, h);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(60.0, aspect, 1.0, 200.0);
    glMatrixMode(GL_MODELVIEW);
}

// Draw a textured cube
void drawTexturedCube() {
    // Enable texture for sides
    glBindTexture(GL_TEXTURE_2D, skyScraperTexture);
    glEnable(GL_TEXTURE_2D);

    glBegin(GL_QUADS);

    // Front face
    glNormal3f(0, 0, 1);
    glTexCoord2f(0, 0); glVertex3f(-0.5f, -0.5f, 0.5f);
    glTexCoord2f(1, 0); glVertex3f(0.5f, -0.5f, 0.5f);
    glTexCoord2f(1, 1); glVertex3f(0.5f, 0.5f, 0.5f);
    glTexCoord2f(0, 1); glVertex3f(-0.5f, 0.5f, 0.5f);

    // Back face
    glNormal3f(0, 0, -1);
    glTexCoord2f(0, 0); glVertex3f(0.5f, -0.5f, -0.5f);
    glTexCoord2f(1, 0); glVertex3f(-0.5f, -0.5f, -0.5f);
    glTexCoord2f(1, 1); glVertex3f(-0.5f, 0.5f, -0.5f);
    glTexCoord2f(0, 1); glVertex3f(0.5f, 0.5f, -0.5f);

    // Left face
    glNormal3f(-1, 0, 0);
    glTexCoord2f(0, 0); glVertex3f(-0.5f, -0.5f, -0.5f);
    glTexCoord2f(1, 0); glVertex3f(-0.5f, -0.5f, 0.5f);
    glTexCoord2f(1, 1); glVertex3f(-0.5f, 0.5f, 0.5f);
    glTexCoord2f(0, 1); glVertex3f(-0.5f, 0.5f, -0.5f);

    // Right face
    glNormal3f(1, 0, 0);
    glTexCoord2f(0, 0); glVertex3f(0.5f, -0.5f, 0.5f);
    glTexCoord2f(1, 0); glVertex3f(0.5f, -0.5f, -0.5f);
    glTexCoord2f(1, 1); glVertex3f(0.5f, 0.5f, -0.5f);
    glTexCoord2f(0, 1); glVertex3f(0.5f, 0.5f, 0.5f);

    glEnd();

    glDisable(GL_TEXTURE_2D); 

    glColor3f(0.8f, 0.8f, 0.8f); // light grey
    glBegin(GL_QUADS);

    // Top face
    glNormal3f(0, 1, 0);
    glVertex3f(-0.5f, 0.5f, 0.5f);
    glVertex3f(0.5f, 0.5f, 0.5f);
    glVertex3f(0.5f, 0.5f, -0.5f);
    glVertex3f(-0.5f, 0.5f, -0.5f);

    glEnd();
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();
    setDirectionalLight(isDay); // add Day/Night Scene

    // Camera View
    gluLookAt(camX, camY, camZ,   // eye position
        camX + dirX, camY + dirY, camZ + dirZ,      // look at center
        0.0f, 1.0f, 0.0f);     // up direction

    // Ground
    glColor3f(0.4f, 0.8f, 0.4f);
    glBegin(GL_QUADS);
	glNormal3f(0.0f, 1.0f, 0.0f); // Upward normal
    glVertex3f(-50.0f, 0.0f, -50.0f);
    glVertex3f(50.0f, 0.0f, -50.0f);
    glVertex3f(50.0f, 0.0f, 50.0f);
    glVertex3f(-50.0f, 0.0f, 50.0f);
    glEnd();

    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, buildingTexture);
    glColor3f(1.0f, 1.0f, 1.0f);

    // skyscrapers 
	glShadeModel(GL_FLAT); // Flat shading for buildings
    for (int i = 0; i < gridSize; ++i) {
        for (int j = 0; j < gridSize; ++j) {
            float height = buildingHeights[i][j];
            float x = (i - 2) * 10.0f;
            float z = (j - 2) * 10.0f;

            glPushMatrix();
            glTranslatef(x, height / 2.0f, z);
            glScalef(3.0f, height, 3.0f);
			drawTexturedCube();
            glPopMatrix();
        }
	}
    glDisable(GL_TEXTURE_2D);

    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, envTexture);
    glTexGeni(GL_S, GL_TEXTURE_GEN_MODE, GL_SPHERE_MAP);
    glTexGeni(GL_T, GL_TEXTURE_GEN_MODE, GL_SPHERE_MAP);
    glEnable(GL_TEXTURE_GEN_S);
    glEnable(GL_TEXTURE_GEN_T);
    glColor3f(1.0f, 1.0f, 1.0f);

	drawFlyingCars(); // flying cars function
    setCarSpotlights(); // car head lights
	drawDrones(); // drones function
	setDronelights(); // drone spot lights

    glDisable(GL_TEXTURE_GEN_S);
    glDisable(GL_TEXTURE_GEN_T);
    glDisable(GL_TEXTURE_2D);

    glutSwapBuffers();
}

void drawFlyingCars() {
	glShadeModel(GL_SMOOTH); // Smooth shading for cars
    for (int i = 0; i < 5; ++i) {
        if (carsMoving) cars[i].time += 0.5f;
        const Car& c = cars[i];

        float t = fmod(c.time * c.speed, 4.0f); 
        int segment = (int)t;
        float localT = t - segment;

        // segment endpoints
        float x1 = c.corner[segment][0];
        float z1 = c.corner[segment][1];
        float x2 = c.corner[(segment + 1) % 4][0];
        float z2 = c.corner[(segment + 1) % 4][1];

        float x = x1 + (x2 - x1) * localT;
        float z = z1 + (z2 - z1) * localT;
        float y = c.height + sin(c.time * 0.2f + i) * 0.5f;

        float dx = x2 - x1;
        float dz = z2 - z1;
        float angle = atan2(dz, dx) * (180.0f / M_PI);

        glPushMatrix();
        glTranslatef(x, y, z);
        glRotatef(-angle, 0.0f, 1.0f, 0.0f);
        glScalef(c.scale * 2.0f, c.scale, c.scale);
        glColor3f(c.r, c.g, c.b);
        glutSolidCube(1.0f);
        glPopMatrix();
    }
}

void drawDrones() {
	glShadeModel(GL_SMOOTH); // Smooth shading for drones
    for (int i = 0; i < 4; ++i) {
        Drone& d = drones[i];
        if (d.active) d.time += 0.5f;

        float angle = d.time * d.speed + d.offset;
        float x = d.x0 + cos(angle) * d.radius;
        float z = d.z0 + sin(angle) * d.radius;
        float y = d.height + sin(angle * 2.5f) * 0.3f;

        glPushMatrix();
        glTranslatef(x, y, z);
        glRotatef(d.time * 40.0f + i * 30.0f, 0.0f, 1.0f, 0.0f);
        glColor3f(d.r, d.g, d.b);
        glutSolidSphere(0.7f, 16, 16);
        glPopMatrix();
    }
}

// Simulate Sunlight (Directional Light)
void setDirectionalLight(bool isDay) {
    if (isDay) {
        GLfloat lightColor[] = { 1.0f, 1.0f, 0.9f, 1.0f }; // color of Sunlight
        GLfloat lightDir[] = { -0.5f, -1.0, -0.3f, 0.0f }; // direction of light
    
        glEnable(GL_LIGHT0);
        glLightfv(GL_LIGHT0, GL_DIFFUSE, lightColor);
        glLightfv(GL_LIGHT0, GL_POSITION, lightDir);
    } else {
        GLfloat ambientColor[] = { 0.1f, 0.1f, 0.2f, 1.0f }; // color of night light

        glDisable(GL_LIGHT0); // Turn off sunlight
        glLightModelfv(GL_LIGHT_MODEL_AMBIENT, ambientColor); // Global ambient light
    }

}

// Simulate Headlights (Spot Light)
void setCarSpotlights() {
    if (!isDay) {
        for (int i = 0; i < 5; ++i) {
            const Car& c = cars[i];

            float t = fmod(c.time * c.speed, 4.0f);
            int segment = (int)t;
            float localT = t - segment;

            float x1 = c.corner[segment][0];
            float z1 = c.corner[segment][1];
            float x2 = c.corner[(segment + 1) % 4][0];
            float z2 = c.corner[(segment + 1) % 4][1];

            float x = x1 + (x2 - x1) * localT;
            float z = z1 + (z2 - z1) * localT;
            float y = c.height;

            float dx = x2 - x1;
            float dz = z2 - z1;
            float length = sqrt(dx * dx + dz * dz);
            float dirX = dx / length;
            float dirZ = dz / length;

            GLfloat lightPos[] = { x, y, z, 1.0f };
            GLfloat spotDir[] = { dirX, -0.2f, dirZ }; // downward angle
            GLfloat lightColor[] = { c.r, c.g, c.b, 1.0f };

            GLenum lightID = GL_LIGHT1 + i;
            glEnable(lightID);
            glLightfv(lightID, GL_POSITION, lightPos);
            glLightfv(lightID, GL_SPOT_DIRECTION, spotDir);
            glLightfv(lightID, GL_DIFFUSE, lightColor);
            glLightf(lightID, GL_SPOT_CUTOFF, 30.0f);
            glLightf(lightID, GL_SPOT_EXPONENT, 10.0f);
        }
    }
    else {
        for (int i = 0; i < 5; ++i) {
            glDisable(GL_LIGHT1 + i);
        }
    }
}

// simulate Drone Spot Light
void setDronelights() {
    if (!isDay) {
        for (int i = 0; i < 4; ++i) {
            const Drone& d = drones[i];
            if (d.active) {
                float angle = d.time * d.speed + d.offset;
                float x = d.x0 + cos(angle) * d.radius;
                float z = d.z0 + sin(angle) * d.radius;
                float y = d.height;

                GLfloat lightPos[] = { x, y, z, 1.0f };
                GLfloat spotDir[] = { 0.0f, -1.0f, 0.0f };
                GLfloat lightColor[] = { d.r, d.g, d.b, 1.0f };

                GLenum lightID = GL_LIGHT2 + i;
                glEnable(lightID);
                glLightfv(lightID, GL_POSITION, lightPos);
                glLightfv(lightID, GL_SPOT_DIRECTION, spotDir);
                glLightfv(lightID, GL_DIFFUSE, lightColor);
                glLightf(lightID, GL_SPOT_CUTOFF, 45.0f);
                glLightf(lightID, GL_SPOT_EXPONENT, 5.0f);
            }
            else {
                glDisable(GL_LIGHT6 + i);
            }
        }
    }
    else {
        for (int i = 0; i < 4; ++i) {
            glDisable(GL_LIGHT6 + i);
        }
    }
}

GLuint loadTexture(const char* filename) {
    int width, height, channels;
    unsigned char* data = stbi_load(filename, &width, &height, &channels, 0);
    if (!data) {
        printf("Failed to load texture: %s\n", filename);
        return 0;
    }

    GLuint textureID;
    glGenTextures(1, &textureID);
    glBindTexture(GL_TEXTURE_2D, textureID);

    GLenum format = (channels == 3) ? GL_RGB : GL_RGBA;

    glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);

    // Texture settings
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    stbi_image_free(data);
    return textureID;
}


void init() {
    glEnable(GL_DEPTH_TEST); // z-buffer
	glEnable(GL_LIGHTING); // enable lighting
	glEnable(GL_NORMALIZE); // normalize for scaling
	glEnable(GL_COLOR_MATERIAL); // color material
    glClearColor(0.1f, 0.1f, 0.2f, 1.0f); // Night sky 
	updateCameraDirection(); // nitialize camera direction

    //  generate random building Heights
    for (int i = 0; i < gridSize; ++i) {
        for (int j = 0; j < gridSize; ++j) {
            buildingHeights[i][j] = 5.0f + rand() % 10;
        }
	}
	buildingTexture = loadTexture("building.jpg");
	envTexture = loadTexture("envmap.jpg");
	skyScraperTexture = loadTexture("Textures/glass_panel.jpg");
}


int main(int argc, char** argv) {

    glutInit(&argc, argv); // Initialize GLUT
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH); 
    glutInitWindowSize(800, 600);
    glutCreateWindow("Futuristic City"); 
    glutSetCursor(GLUT_CURSOR_NONE);
    
    init(); // Initialize OpenGL
    glutDisplayFunc(display); // display callback
    glutReshapeFunc(reshape); // reshape callback
	glutKeyboardFunc(handleKeyboard); // keyboard callback
	glutPassiveMotionFunc(handleMouseMotion); // mouse motion callback
    glutIdleFunc([]() {
        glutPostRedisplay(); // redraw scene
		});
    glutMainLoop(); // start event loop

    return 0;
}
