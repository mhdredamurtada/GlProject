#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <cmath>
#include <filesystem>
#include <iostream>
#include <vector>

#include "shaderClass.h"
#include "Camera.h"
#include "Collision.h"
#include "PathUtils.h"
#include "Texture.h"
#include "scene/Terrain.h"
#include "scene/RocketPad.h"
#include "scene/HousesDistrict.h"
#include "scene/KrustyKrab.h"
#include "scene/JellyfishFields.h"
#include "scene/Harbor.h"

const unsigned int WINDOW_WIDTH = 1280;
const unsigned int WINDOW_HEIGHT = 720;

namespace
{
	std::vector<Texture> LoadTextureIfAvailable(const std::string& relativePath, const char* texType)
	{
		std::vector<Texture> result;
		std::string resolved = PathUtils::ResolveAssetPath(relativePath);
		std::error_code ec;

		if (!std::filesystem::exists(resolved, ec) || ec)
		{
			std::cerr << "[Texture Fallback] Missing texture: " << relativePath
			          << " (resolved: " << resolved << ") -> keeping color fallback." << std::endl;
			return result;
		}

		try
		{
			result.emplace_back(resolved.c_str(), texType, 0);
		}
		catch (const std::exception& ex)
		{
			std::cerr << "[Texture Fallback] Failed loading " << resolved
			          << ": " << ex.what() << " -> keeping color fallback." << std::endl;
			result.clear();
		}

		return result;
	}
}

void framebufferSizeCallback(GLFWwindow* window, int width, int height)
{
	if (width <= 0 || height <= 0)
		return;

	glViewport(0, 0, width, height);

	Camera* cam = static_cast<Camera*>(glfwGetWindowUserPointer(window));
	if (cam != nullptr)
	{
		cam->width = width;
		cam->height = height;
	}
}

int main()
{
	if (!glfwInit())
	{
		std::cerr << "Failed to initialize GLFW" << std::endl;
		return -1;
	}

	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

	GLFWwindow* window = glfwCreateWindow(
		WINDOW_WIDTH,
		WINDOW_HEIGHT,
		"Bikini Bottom - Underwater Environment",
		nullptr,
		nullptr
	);

	if (window == nullptr)
	{
		std::cerr << "Failed to create GLFW window" << std::endl;
		glfwTerminate();
		return -1;
	}

	glfwMakeContextCurrent(window);
	glfwSetFramebufferSizeCallback(window, framebufferSizeCallback);

	if (glfwRawMouseMotionSupported())
		glfwSetInputMode(window, GLFW_RAW_MOUSE_MOTION, GLFW_TRUE);

	glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

	if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
	{
		std::cerr << "Failed to initialize GLAD" << std::endl;
		glfwDestroyWindow(window);
		glfwTerminate();
		return -1;
	}

	glViewport(0, 0, WINDOW_WIDTH, WINDOW_HEIGHT);
	glEnable(GL_DEPTH_TEST);
	glDisable(GL_CULL_FACE);

	std::string vertPath = PathUtils::ResolveAssetPath("resources/shaders/default.vert");
	std::string fragPath = PathUtils::ResolveAssetPath("resources/shaders/default.frag");
	Shader shaderProgram(vertPath.c_str(), fragPath.c_str());

	Camera camera(WINDOW_WIDTH, WINDOW_HEIGHT, glm::vec3(0.0f, 6.0f, 22.0f));
	camera.cursorLocked = true;
	camera.firstClick = true;
	camera.hasLastMouse = false;
	glfwSetWindowUserPointer(window, &camera);

	std::vector<Texture> sandTextures = LoadTextureIfAvailable("resources/textures/sand.jpeg", "diffuse");

	HousesDistrictTextures houseTextures;
	houseTextures.pineapple = LoadTextureIfAvailable("resources/textures/pineapple.jpeg", "diffuse");
	houseTextures.rock = LoadTextureIfAvailable("resources/textures/rock.jpeg", "diffuse");
	houseTextures.road = LoadTextureIfAvailable("resources/textures/road.jpeg", "diffuse");

	Terrain terrain(120.0f, 120.0f, 120, 120, sandTextures);
	RocketPad rocketPad(-18.0f, -15.0f);
	HousesDistrict housesDistrict(glm::vec2(4.5f, -10.0f), glm::vec2(-6.0f, -10.0f), houseTextures);
	KrustyKrab krustyKrab(14.0f, 8.0f, -20.0f);
	JellyfishFields jellyfishFields(-25.0f, 18.0f);
	Harbor harbor(22.0f, -22.0f);

	Collision collision(58.0f, 1.0f);
	collision.BuildSceneColliders();

	bool rKeyWasPressed = false;
	bool eKeyWasPressed = false;
	bool kKeyWasPressed = false;

	glm::vec4 lightColor = glm::vec4(0.85f, 0.95f, 1.0f, 1.0f);
	glm::vec3 lightPos = glm::vec3(20.0f, 50.0f, 20.0f);
	glm::vec3 fogColor = glm::vec3(0.05f, 0.25f, 0.35f);

	shaderProgram.Activate();
	glUniform4f(glGetUniformLocation(shaderProgram.ID, "lightColor"), lightColor.x, lightColor.y, lightColor.z, lightColor.w);
	glUniform3f(glGetUniformLocation(shaderProgram.ID, "lightPos"), lightPos.x, lightPos.y, lightPos.z);
	glUniform3f(glGetUniformLocation(shaderProgram.ID, "fogColor"), fogColor.x, fogColor.y, fogColor.z);
	glUniform1f(glGetUniformLocation(shaderProgram.ID, "fogDensity"), 0.012f);
	glUniform1f(glGetUniformLocation(shaderProgram.ID, "objectAlpha"), 1.0f);

	float lastFrame = static_cast<float>(glfwGetTime());
	float cruiseAngle = 0.0f;

	while (!glfwWindowShouldClose(window))
	{
		float currentFrame = static_cast<float>(glfwGetTime());
		float deltaTime = currentFrame - lastFrame;
		lastFrame = currentFrame;

		bool rKeyPressed = glfwGetKey(window, GLFW_KEY_R) == GLFW_PRESS;
		if (rKeyPressed && !rKeyWasPressed)
		{
			rocketPad.ToggleLaunchOrReset();
		}
		rKeyWasPressed = rKeyPressed;

		bool eKeyPressed = glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS;
		if (eKeyPressed && !eKeyWasPressed)
		{
			housesDistrict.ToggleDoor();
		}
		eKeyWasPressed = eKeyPressed;

		bool kKeyPressed = glfwGetKey(window, GLFW_KEY_K) == GLFW_PRESS;
		if (kKeyPressed && !kKeyWasPressed)
		{
			krustyKrab.ToggleDoors();
		}
		kKeyWasPressed = kKeyPressed;

		cruiseAngle += deltaTime * 0.22f;
		const float cruiseRadiusX = 28.0f;
		const float cruiseRadiusZ = 24.0f;
		glm::vec3 cruisePos(
			std::cos(cruiseAngle) * cruiseRadiusX,
			7.5f + std::sin(cruiseAngle * 2.0f) * 1.2f,
			std::sin(cruiseAngle) * cruiseRadiusZ
		);
		glm::vec3 cruiseTangent(
			-std::sin(cruiseAngle) * cruiseRadiusX,
			0.0f,
			std::cos(cruiseAngle) * cruiseRadiusZ
		);
		camera.setDriverSeat(cruisePos, cruiseTangent);

		rocketPad.Update(deltaTime);
		housesDistrict.Update(deltaTime);
		krustyKrab.Update(deltaTime);
		jellyfishFields.Update(deltaTime);
		harbor.Update(deltaTime);

		glClearColor(0.05f, 0.25f, 0.35f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

		glm::vec3 prevCamPos = camera.Position;
		camera.Inputs(window, deltaTime);

		if (camera.mode != DRIVER_SEAT)
		{
			collision.ResolveCameraCollision(camera.Position, prevCamPos, 0.6f);
		}

		camera.updateMatrix(45.0f, 0.1f, 300.0f);

		shaderProgram.Activate();
		glUniform3f(
			glGetUniformLocation(shaderProgram.ID, "camPos"),
			camera.Position.x,
			camera.Position.y,
			camera.Position.z
		);

		terrain.Draw(shaderProgram, camera);
		rocketPad.Draw(shaderProgram, camera);
		housesDistrict.Draw(shaderProgram, camera);
		krustyKrab.Draw(shaderProgram, camera);
		jellyfishFields.Draw(shaderProgram, camera);
		harbor.Draw(shaderProgram, camera);

		glfwSwapBuffers(window);
		glfwPollEvents();
	}

	shaderProgram.Delete();
	glfwDestroyWindow(window);
	glfwTerminate();
	return 0;
}