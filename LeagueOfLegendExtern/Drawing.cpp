#include "Drawing.h"
#include "game.h"

LPCSTR Drawing::lpWindowName = "D3D11 Overlay ImGui";
ImVec2 Drawing::vWindowSize = { 350, 75 };
ImGuiWindowFlags Drawing::WindowFlags = 0;
bool Drawing::bDraw = true;
UI::WindowItem Drawing::lpSelectedWindow = { nullptr, "", "" };

bool Drawing::isActive()
{
	return bDraw == true;
}

void Drawing::Draw()
{
	if (isActive())
	{
		// Draw the window picker.
		// Should be drawed only when the overlay is build as an EXE.
		if (!UI::IsWindowTargeted())
		{
			std::vector<UI::WindowItem> WindowList;
			UI::GetAllWindow(&WindowList);

			if (WindowList.empty())
				return;

			ImGui::SetNextWindowSize({ 400, 100 }, ImGuiCond_Once);
			ImGui::SetNextWindowBgAlpha(1.0f);

			ImGui::Begin("Overlay Target Chooser", &bDraw, WindowFlags);
			{
				if (ImGui::BeginCombo("##combo", lpSelectedWindow.CurrentWindowTitle))
				{
					for (const auto& item : WindowList)
					{
						const bool is_selected = (strcmp(lpSelectedWindow.CurrentWindowTitle, item.CurrentWindowTitle) == 0);
						if (ImGui::Selectable(item.CurrentWindowTitle, is_selected))
							lpSelectedWindow = item;
						if (is_selected)
							ImGui::SetItemDefaultFocus();
					}
					ImGui::EndCombo();
				}
				ImGui::NewLine();
				if (ImGui::Button("Start Overlay"))
				{
					UI::SetTargetWindow(lpSelectedWindow.CurrentWindow);
				}
			}
			ImGui::End();

			return;
		}

		ImGui::SetNextWindowSize(vWindowSize, ImGuiCond_Once);
		ImGui::SetNextWindowBgAlpha(1.0f);
		ImGui::Begin(lpWindowName, &bDraw, WindowFlags);
		{

			ImGui::Text("Create your own menu.");

			ImGui::Text("Application average %.3f ms/frame (%.1f FPS)", 1000.0f / ImGui::GetIO().Framerate, ImGui::GetIO().Framerate);
		}
		ImGui::End();
	}

	if (GetAsyncKeyState(VK_INSERT) & 1)
		bDraw = !bDraw;

	// 下面是绘制 Missile 的部分
	//std::lock_guard<std::mutex> lock(missileMutex);  // 锁住 vector 保护
	if (!listOfMissiles.empty())
	{
		for (const auto& missile : listOfMissiles)
		{
			Vector4 v4 = missile;  // 获取 Vector4，包含两个点的坐标
			ImVec2 point1 = ImVec2(v4.x, v4.y);  // (x, y) 为第一个点
			ImVec2 point2 = ImVec2(v4.z, v4.w);  // (w, z) 为第二个点

			// 绘制这两个点之间的直线
			ImGui::GetWindowDrawList()->AddLine(point1, point2, IM_COL32(255, 0, 0, 255), 2.0f);  // 红色，线宽为2
		}
	}

	ImVec2 p1 = ImVec2(100, 100);
	ImVec2 p2 = ImVec2(1000, 1000);
	ImGui::GetWindowDrawList()->AddLine(p1, p2, IM_COL32(255, 0, 0, 255), 2.0f);
}