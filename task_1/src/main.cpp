#include <iostream>

#include "../include/detector.hpp"
#include "../include/solver.hpp"
#include "../include/img_tools.hpp"
#include <fmt/format.h>

int main()
{
    cv::Mat img;

    cv::VideoCapture cap("vision/video.avi");

    while(true){
        cap >> img;
        if(img.empty())break;
        
        task::Detector detector;
        auto armors = detector.detect(img);

        if(!armors.empty()){
            auto armor = armors.front();

            //  1. 定义 Solver
            task::Solver solver;

            //  2. 调用 solvePnP 解出平移向量与旋转向量
            if(solver.solve(task::object_points, armor.points))
            {
                //  3. 旋转向量 -> 旋转矩阵 -> 欧拉角
                solver.vec2mat(solver.getRvec());
                solver.mat2euler(solver.getRmat());

                //  4. 取 6 自由度数据并可视化
                auto dofs = solver.get6dof();
                tool::draw_gui(img, armor.points,
                               fmt::format("x{: .3f} y{: .3f} z{: .3f}  yaw{: .2f} pitch{: .2f} roll{: .2f}",
                                           dofs.position[0], dofs.position[1], dofs.position[2],
                                           dofs.euler[0], dofs.euler[1], dofs.euler[2]),
                               cv::Point(10, 50));
            }
        }
        if(cv::waitKey(15) == 'q')
        {
            break;
        }
        //
        
    }
    
    
    //
    return 0;
}