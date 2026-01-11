#include "App.h"
#include <algorithm>
#include "MyMath.h"
#include "imgui/imgui.h"
#include "MyUtil.h"
#include "Camera.h"
#include "Channels.h"

namespace dx = DirectX;

App::App(const std::string& commandLine)
	:
	commandLine(commandLine),
	wnd(1280, 720, "My DirectX Framework"),
	scriptCommander(TokenizeQuoted(commandLine)),
	light(wnd.Gfx(), { 10.0f,40.0f,0.0f })
{
	cameras.AddCamera(std::make_unique<Camera>(wnd.Gfx(), "A", dx::XMFLOAT3{ -13.5f,6.0f,3.5f }, 0.0f, PI / 2.0f));
	cameras.AddCamera(std::make_unique<Camera>(wnd.Gfx(), "B", dx::XMFLOAT3{ -13.5f,28.8f,-6.4f }, PI / 180.0f * 13.0f, PI / 180.0f * 61.0f));
	cameras.AddCamera(light.ShareCamera());

	cube.SetPos({ 10.0f,5.0f,6.0f });
	redSphere.SetPos({ 0.0f,0.0f,0.0f });
	greenSphere.SetPos({ 4.0f,4.0f,4.0f });
	texSphere.SetPos({ 8.0f,8.0f,8.0f });

	cube.LinkTechniques(rg);
	redSphere.LinkTechniques(rg);
	greenSphere.LinkTechniques(rg);
	texSphere.LinkTechniques(rg);
	light.LinkTechniques(rg);
	cameras.LinkTechniques(rg);

	rg.BindShadowCamera(*light.ShareCamera());
}
void App::HandleInput(float dt)
{
	while (const auto e = wnd.kbd.ReadKey())
	{
		if (!e->IsPress())
		{
			continue;
		}

		switch (e->GetCode())
		{
		case VK_ESCAPE:
			if (wnd.CursorEnabled())
			{
				wnd.DisableCursor();
				wnd.mouse.EnableRaw();
			}
			else
			{
				wnd.EnableCursor();
				wnd.mouse.DisableRaw();
			}
			break;
		}
	}

	float speed = 2 * dt;

	if (!wnd.CursorEnabled())
	{
		if (wnd.kbd.KeyIsPressed('W'))
		{
			cameras->Translate({ 0.0f,0.0f,speed });
		}
		if (wnd.kbd.KeyIsPressed('A'))
		{
			cameras->Translate({ -speed,0.0f,0.0f });
		}
		if (wnd.kbd.KeyIsPressed('S'))
		{
			cameras->Translate({ 0.0f,0.0f,-speed });
		}
		if (wnd.kbd.KeyIsPressed('D'))
		{
			cameras->Translate({ speed,0.0f,0.0f });
		}
		if (wnd.kbd.KeyIsPressed(VK_SPACE))
		{
			cameras->Translate({ 0.0f,speed,0.0f });
		}
		if (wnd.kbd.KeyIsPressed(VK_SHIFT))
		{
			cameras->Translate({ 0.0f,-speed,0.0f });
		}
	}

	while (const auto delta = wnd.mouse.ReadRawDelta())
	{
		if (!wnd.CursorEnabled())
		{
			cameras->Rotate((float)delta->x, (float)delta->y);
		}
	}
}

void App::DoFrame(float dt)
{
	wnd.Gfx().BeginFrame(0.07f, 0.0f, 0.12f);
	light.Bind(wnd.Gfx(), cameras->GetMatrix());
	rg.BindMainCamera(cameras.GetActiveCamera());

	light.Submit(Chan::main);
	cube.Submit(Chan::main);
	redSphere.Submit(Chan::main);
	greenSphere.Submit(Chan::main);
	texSphere.Submit(Chan::main);
	cameras.Submit(Chan::main);

	rg.Execute(wnd.Gfx());


	// imgui windows
	cameras.SpawnWindow(wnd.Gfx());
	light.SpawnControlWindow();
	cube.SpawnControlWindow(wnd.Gfx(), "Cube 1");
	redSphere.SpawnControlWindow(wnd.Gfx(), "RedSphere");
	greenSphere.SpawnControlWindow(wnd.Gfx(), "GreenSphere");
	texSphere.SpawnControlWindow(wnd.Gfx(), "TexSphere");

	// present
	wnd.Gfx().EndFrame();
	rg.Reset();
}


App::~App()
{
}

int App::Go()
{
	while (true)
	{
		if (const auto ecode = Window::ProcessMessages())
		{
			return *ecode;
		}
		const auto dt = timer.Mark() * speed_factor;
		HandleInput(dt);
		DoFrame(dt);
	}
}