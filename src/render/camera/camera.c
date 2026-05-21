#include "../../includes/camera.h"
#include <math.h>

Camera camera;

void cameraInit(Camera *cam, vec3 position) {
  glm_vec3_copy(position, cam->pos);
  glm_vec3_copy((vec3){0.0f, 1.0f, 0.0f}, cam->worldUp);

  cam->yaw = CAMERA_DEFAULT_YAW;
  cam->pitch = CAMERA_DEFAULT_PITCH;
  cam->speed = CAMERA_DEFAULT_SPEED;
  cam->sensitivity = CAMERA_DEFAULT_SENSITIVITY;

  cameraUpdateVectors(cam);
}

void cameraUpdateVectors(Camera *cam) {
  float yawRad = glm_rad(cam->yaw);
  float pitchRad = glm_rad(cam->pitch);

  vec3 front;
  front[0] = cosf(yawRad) * cosf(pitchRad);
  front[1] = sinf(pitchRad);
  front[2] = sinf(yawRad) * cosf(pitchRad);
  glm_vec3_normalize(front);
  glm_vec3_copy(front, cam->front);

  glm_vec3_cross(cam->front, cam->worldUp, cam->right);
  glm_vec3_normalize(cam->right);

  glm_vec3_cross(cam->right, cam->front, cam->up);
  glm_vec3_normalize(cam->up);
}

void cameraGetViewMatrix(Camera *cam, mat4 dest) {
  vec3 center;
  glm_vec3_add(cam->pos, cam->front, center);
  glm_lookat(cam->pos, center, cam->up, dest);
}

char cameraProcessKeyboard(Camera *cam, int key, float deltaTime) {
  float velocity = cam->speed * deltaTime;
  vec3 tmp;

  switch (key) {
  case 0: 
    glm_vec3_scale(cam->front, velocity, tmp);
    glm_vec3_add(cam->pos, tmp, cam->pos);
    return 1;
  case 1: 
    glm_vec3_scale(cam->front, velocity, tmp);
    glm_vec3_sub(cam->pos, tmp, cam->pos);
    return 1;
  case 2: 
    glm_vec3_scale(cam->right, velocity, tmp);
    glm_vec3_sub(cam->pos, tmp, cam->pos);
    return 1;
  case 3:
    glm_vec3_scale(cam->right, velocity, tmp);
    glm_vec3_add(cam->pos, tmp, cam->pos);
    return 1;
  }
  return 0;
}

void cameraProcessMouse(Camera *cam, float xoffset, float yoffset) {
  xoffset *= cam->sensitivity;
  yoffset *= cam->sensitivity;

  cam->yaw += xoffset;
  cam->pitch += yoffset;

  if (cam->pitch > 89.0f)
    cam->pitch = 89.0f;
  if (cam->pitch < -89.0f)
    cam->pitch = -89.0f;

  cameraUpdateVectors(cam);
}