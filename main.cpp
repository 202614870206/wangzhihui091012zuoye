// 自习室计费单 —— C++17（第四章延伸至第六章）
// 编译：g++ -std=c++17 main.cpp -o main
#include <iostream>
#include <cstdio>
#include <string>
#include <vector>
#include <memory>
using namespace std;

// ===================== Time 类（沿用第四章）=====================
class Time {
    int hour, minute;
public:
    Time(int h = 0, int m = 0) : hour(h), minute(m) {}
    int toMinutes() const { return hour * 60 + minute; }
    void show() const { printf("%02d:%02d", hour, minute); }
};

// ===================== 座位类型 =====================
enum SeatType { Standard, Quiet };

// ===================== StudySession 类（含 03 新增接口）=====================
class StudySession {
    int id;
    SeatType seat;
    Time start;
    Time end;
    string name;      // 新增：保留姓名中的空格
    bool finished;
    int fee;
public:
    StudySession(int i = 0, SeatType s = Standard, Time st = Time(), string n = "")
        : id(i), seat(s), start(st), end(0, 0), name(n), finished(false), fee(0) {}

    int    getId() const { return id; }
    string getName() const { return name; }
    void   setName(string n) { name = n; }
    bool   isFinished() const { return finished; }

    bool finish(Time t) {
        if (finished) return false;
        if (t.toMinutes() <= start.toMinutes()) return false;
        end = t;
        finished = true;
        fee = computeFee();
        return true;
    }

    int durationMinutes() const {
        return finished ? (end.toMinutes() - start.toMinutes()) : 0;
    }
    int feeYuan() const { return fee; }

    int computeFee() const {
        int dur   = durationMinutes();
        int unit  = (seat == Standard) ? 2 : 3;
        int seg   = (dur + 29) / 30;
        return seg * unit;
    }

    void show() const {
        cout << id << " | " << name << " | "
             << (seat == Standard ? "标准座" : "安静座") << " | ";
        start.show(); cout << "-";
        if (finished) end.show(); else cout << "--:--";
        cout << " | " << durationMinutes() << "分钟 | "
             << fee << "元 | " << (finished ? "已结束" : "使用中") << endl;
    }
};

// ===================== 04 三个数组函数 =====================
StudySession* findById(StudySession* a, int n, int id) {
    for (int i = 0; i < n; i++)
        if (a[i].getId() == id) return &a[i];
    return nullptr;
}
int countFinished(const StudySession* a, int n) {
    int c = 0;
    for (int i = 0; i < n; i++) if (a[i].isFinished()) c++;
    return c;
}
int totalFee(const StudySession* a, int n) {
    int s = 0;
    for (int i = 0; i < n; i++) s += a[i].feeYuan();
    return s;
}

// ===================== 07 拓展 C：动态内存 =====================
void expandC() {
    cout << "\n===== 拓展C 动态内存 new[]/delete[] 与 unique_ptr =====" << endl;
    StudySession* arr = new StudySession[3]{
        StudySession(101, Standard, Time(8, 0), "A"),
        StudySession(202, Standard, Time(8, 0), "B"),
        StudySession(303, Standard, Time(8, 0), "C")
    };
    arr[0].finish(Time(9, 0));

    StudySession* pAddr = arr;            // 复制地址 -> 指向同一对象
    pAddr[1].finish(Time(10, 0));         // 改变 arr[1]

    StudySession* copy = new StudySession[3];   // 逐项复制内容 -> 独立对象
    for (int i = 0; i < 3; i++) copy[i] = arr[i];
    copy[2].finish(Time(11, 0));          // 不影响 arr[2]

    cout << "复制地址 pAddr：arr[1] finished=" << arr[1].isFinished()
         << "（改地址会改原元素）" << endl;
    cout << "逐项复制内容：arr[2] finished=" << arr[2].isFinished()
         << "，copy[2] finished=" << copy[2].isFinished() << endl;

    delete[] arr;
    delete[] copy;

    unique_ptr<StudySession> up(new StudySession(404, Quiet, Time(8, 0), "D"));
    up->finish(Time(9, 30));
    cout << "unique_ptr 费用对象 fee=" << up->feeYuan()
         << " 元，离开作用域自动释放" << endl;
}

// ===================== 05 演示数据 + 06 必做测试 =====================
int main() {
    StudySession records[3] = {
        StudySession(101, Standard, Time(8, 10), "张同学"),
        StudySession(202, Quiet,    Time(9, 0),  "李同学"),
        StudySession(303, Standard, Time(10, 0), "Chen Ming")
    };
    int n = 3;

    records[0].finish(Time(9, 5));
    records[1].finish(Time(10, 31));

    cout << "===== 全部记录 =====" << endl;
    for (int i = 0; i < n; i++) records[i].show();
    cout << "\n===== 汇总 =====" << endl;
    cout << "已结束 " << countFinished(records, n) << " 条，使用中共 "
         << (n - countFinished(records, n)) << " 条，总费用 "
         << totalFee(records, n) << " 元" << endl;

    cout << "\n===== 06 必做测试 =====" << endl;
    Time t1, t2(8, 10);
    cout << "1) "; t1.show(); cout << " / " << t1.toMinutes()
         << "分钟 ; "; t2.show(); cout << " / " << t2.toMinutes() << "分钟" << endl;

    StudySession s2(102, Standard, Time(8, 0), "test");
    cout << "2) isFinished=" << s2.isFinished() << " 时长="
         << s2.durationMinutes() << " 费用=" << s2.feeYuan() << endl;

    StudySession s5(103, Standard, Time(9, 0), "a");
    cout << "5) " << s5.finish(Time(9, 0)) << " " << s5.finish(Time(8, 0))
         << " " << s5.finish(Time(10, 0)) << endl;
    cout << "6) " << s5.finish(Time(11, 0)) << " 费用=" << s5.feeYuan()
         << " 状态不变" << endl;

    cout << "7) 101命中=" << (findById(records, n, 101) != nullptr)
         << " 303命中=" << (findById(records, n, 303) != nullptr)
         << " 999为null=" << (findById(records, n, 999) == nullptr) << endl;

    StudySession r8[3] = {
        StudySession(101, Standard, Time(8, 0), "A"),
        StudySession(202, Standard, Time(8, 0), "B"),
        StudySession(303, Standard, Time(8, 0), "C")
    };
    StudySession* p = findById(r8, 3, 101);
    if (p) p->finish(Time(9, 0));
    cout << "8) finished: ";
    for (int i = 0; i < 3; i++) cout << r8[i].isFinished() << " ";
    cout << endl;

    cout << "9) 已结束=" << countFinished(records, n)
         << " 总费用=" << totalFee(records, n)
         << " ; n=0: " << countFinished(records, 0) << " "
         << totalFee(records, 0) << endl;

    StudySession backup = records[0];
    cout << "10) 原记录费用=" << records[0].feeYuan()
         << " backup费用=" << backup.feeYuan()
         << "（backup不加入原数组汇总）" << endl;

    StudySession s11(104, Standard, Time(8, 0), "Chen Ming");
    cout << "11) 姓名=[" << s11.getName() << "]" << endl;

    expandC();
    return 0;
}
