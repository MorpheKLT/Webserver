// #include <iostream>
// using namespace std;

// int main(int arg_cnt, char* args[]){
//     cout << "Project initialized!" << endl;
//     return 0;
// }

#include <iostream>
#include <chrono>
#include <thread>
#include "./include/heaptimer.h"  // 假设你的 HeapTimer 类已经定义好了

using namespace std;

// 简单回调函数
void callback(int id) {
    auto now = chrono::system_clock::now();
    auto ms = chrono::duration_cast<chrono::milliseconds>(now.time_since_epoch()).count();
    cout << "Timer " << id << " triggered at " << ms << " ms" << endl;
}

int main() {
    HeapTimer timer;

    // 添加三个定时器，单位毫秒
    timer.add(1, 1000, [](){ callback(1); }); // 1秒后触发
    timer.add(2, 2000, [](){ callback(2); }); // 2秒后触发
    timer.add(3, 1500, [](){ callback(3); }); // 1.5秒后触发

    // 模拟事件循环
    while (true) {
        int wait_time = timer.GetNextTick(); // 返回下一个超时的时间
        if (wait_time == (int)-1) break;     // 没有定时器了就退出
        std::this_thread::sleep_for(MS(wait_time));
    }

    cout << "All timers done!" << endl;
    return 0;
}