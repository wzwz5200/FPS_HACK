// ConsoleApplication39.cpp : 此文件包含 "main" 函数。程序执行将在此处开始并结束。
//

#include <iostream>
#include "hack.h"



#include "SimpleOV.hpp"
#include "test.h"
bool ESP = false;

int main()

{
    InitDPI();
   
    overlay::SetupWindow();
    if (!(overlay::CreateDeviceD3D(overlay::Window)))
        return 1;

    while (!overlay::ShouldQuit)
    {
       
        overlay::Render();

        // Access ImGui IO for FPS calculation
        ImGuiIO& io = ImGui::GetIO();
        float fps = 1.0f / io.DeltaTime;

        ImGui::Begin("ImGui");

       
        // Display FPS in the window
        ImGui::Text("FPS: %.2f", fps);

        ImGui::Checkbox(u8"ESP", &ESP);
        if (ESP)
        {
            ZfDriver::Install();

            static GameA gameInstance; // 创建静态实例，确保只创建一次
         
               
            gameInstance.InitCheat();
           
        
       
         



            // Test


            



        }


        if (ImGui::Button("test"))
        {
            ZfDriver::Install();
            for (int i = 0; i < 100000; i++)
            {
                int pid = ZfDriver::GetProcessId(L"ConsoleApplication40.exe");



                std::cout << "TEST:" << pid << std::endl;
                TEST(pid);
            }
       
            
        }

        ImGui::End();

        overlay::EndRender();
    }

    overlay::CloseOverlay();
}
