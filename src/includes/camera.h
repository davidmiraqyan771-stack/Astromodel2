#ifndef CAMERA_H
#define CAMERA_H

#include <cglm/cglm.h>
#include <cglm/types.h>

#define CAMERA_DEFAULT_YAW -90.0f
#define CAMERA_DEFAULT_PITCH 0.0f
#define CAMERA_DEFAULT_SPEED 2.5f
#define CAMERA_DEFAULT_SENSITIVITY 0.1f

typedef struct {
  vec3 pos;
  vec3 front;
  vec3 up;
  vec3 right;
  vec3 worldUp;

  float yaw;
  float pitch;

  float speed;
  float sensitivity;
} Camera;

extern Camera camera;

void cameraInit(Camera *cam, vec3 position);
void cameraUpdateVectors(Camera *cam);
void cameraGetViewMatrix(Camera *cam, mat4 dest);
char cameraProcessKeyboard(Camera *cam, int key, float deltaTime);
void cameraProcessMouse(Camera *cam, float xoffset, float yoffset);

#endif