#pragma once
#include "Window.h"
#include "MyTimer.h"
#include "ImguiManager.h"
#include "CameraContainer.h"
#include "PointLight.h"
#include "TestCube.h"
#include "ScriptCommander.h"
#include "BlurOutlineRenderGraph.h"
#include "TexturedSphere.h"

class App
{
public:
	App(const std::string& commandLine = "");
	int Go();
	~App();
private:
	void DoFrame(float dt);
	void HandleInput(float dt);
private:
	std::string commandLine;
	ImguiManager imgui;
	Window wnd;
	ScriptCommander scriptCommander;
	Rgph::BlurOutlineRenderGraph rg{ wnd.Gfx() };
	MyTimer timer;
	float speed_factor = 1.0f;
	PointLight light;
	CameraContainer cameras;
	TestCube cube{ wnd.Gfx(),4.0f };
	SolidSphere redSphere{ wnd.Gfx(), 1.0f, {1.0f, 0.0f, 0.0f} };
	SolidSphere greenSphere{ wnd.Gfx(), 1.0f, {0.0f, 1.0f, 0.0f} };
	TexturedSphere texSphere{ wnd.Gfx(), 1.0f};
};