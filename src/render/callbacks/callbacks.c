#include "../../includes/callbacks.h"
#include "../../includes/camera.h"
#include "../../includes/config.h"
#include "../../includes/shader.h"
#include <cglm/cglm.h>

extern float lastX;
extern float lastY;

static char firstMouse = 1;
static char mouseLocked = 1;
static char tabWasPressed = 0;

void framebuffer_size_callback(GLFWwindow *window, int width, int height) {
  glViewport(0, 0, width, height);

  float aspect = width / (float)height;

  glm_mat4_identity(projectionMatrix);
  glm_perspective(glm_rad(45.0f), aspect, 0.1f, 100.0f, projectionMatrix);

  programUse(&shaderProgram);
  setMat4Uniform(&shaderProgram, "projection", projectionMatrix);
}

void mouse_callback(GLFWwindow *window, double xpos, double ypos) {
  if (!mouseLocked)
    return;

  if (firstMouse) {
    lastX = (float)xpos;
    lastY = (float)ypos;
    firstMouse = 0;
  }

  float xoffset = (float)xpos - lastX;
  float yoffset = lastY - (float)ypos;

  lastX = (float)xpos;
  lastY = (float)ypos;

  cameraProcessMouse(&camera, xoffset, yoffset);
}

char processInput(GLFWwindow *window, float deltaTime) {
  if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
    glfwSetWindowShouldClose(window, GLFW_TRUE);
  }

  if (glfwGetKey(window, GLFW_KEY_TAB) == GLFW_PRESS) {
    if (!tabWasPressed) {
      tabWasPressed = 1;
      mouseLocked = !mouseLocked;
      if (mouseLocked) {
        glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
        firstMouse = 1;
      } else {
        glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
      }
    }
  } else {
    tabWasPressed = 0;
  }

  char changed = 0;

  if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) {
    changed |= cameraProcessKeyboard(&camera, 0, deltaTime);
  }
  if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) {
    changed |= cameraProcessKeyboard(&camera, 1, deltaTime);
  }
  if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) {
    changed |= cameraProcessKeyboard(&camera, 2, deltaTime);
  }
  if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) {
    changed |= cameraProcessKeyboard(&camera, 3, deltaTime);
  }

  return changed;
}