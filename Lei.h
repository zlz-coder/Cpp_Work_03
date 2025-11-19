#include <iostream>
#include <cmath>
using namespace std;

class Date {
private:
	int year;
	int month;
	int date;
public:
	// 初始化函数
	void Init(int y, int m, int d) {
		year = y;
		month = m;
		date = d;
	}
	// 读数据成员函数
	int getYear() { return year; }
	int getMonth() { return month; }
	int getDate() { return date; }
	// 写数据成员函数
	void setYear(int y) { year = y; }
	void setMonth(int m) { month = m; }
	void setDate(int d) { date = d; }
	// 输出日期信息
	void display() {
		cout << year << "年" << month << "月" << date << "日" << endl;
	}
	// 计算星期几（基姆拉尔森公式）
	int calWeekday() {
		int y = year, m = month, d = date;
		// 处理1月、2月转换为上一年13、14月
		if (m == 1 || m == 2) {
			y--;
			m += 12;
		}
		int weekday = (d + 2 * m + 3 * (m + 1) / 5 + y + y / 4 - y / 100 + y / 400 + 1) % 7;
		// 0-6对应周日-周六，返回对应数值
		return weekday;
	}
};

class Triangle {
private:
	double a, b, c;
public:
	// 初始化函数
	void Init(double sideA, double sideB, double sideC) {
		a = sideA;
		b = sideB;
		c = sideC;
	}
	// 读边长函数
	double getSideA() { return a; }
	double getSideB() { return b; }
	double getSideC() { return c; }
	// 写边长函数
	void setSideA(double sideA) { a = sideA; }
	void setSideB(double sideB) { b = sideB; }
	void setSideC(double sideC) { c = sideC; }
	// 判断能否构成三角形
	bool isTriangle() {
		return (a + b > c) && (a + c > b) && (b + c > a) && a > 0 && b > 0 && c > 0;
	}
	// 计算周长
	double perimeter() {
		return isTriangle() ? (a + b + c) : 0;
	}
	// 计算面积（海伦公式）
	double area() {
		if (!isTriangle()) return 0;
		double p = (a + b + c) / 2;
		return sqrt(p * (p - a) * (p - b) * (p - c));
	}
	// 判断三角形类型（1：直角，2：锐角，3：钝角）
	int typeTriangle() {
		if (!isTriangle()) return 0; // 不构成三角形返回0
		// 找出最长边
		double maxSide = a;
		double x = b, y = c;
		if (b > maxSide) {
			maxSide = b;
			x = a;
			y = c;
		}
		if (c > maxSide) {
			maxSide = c;
			x = a;
			y = b;
		}
		// 平方比较（避免浮点精度问题，用差值判断）
		double diff = x * x + y * y - maxSide * maxSide;
		if (fabs(diff) < 1e-6) return 1; // 直角
		else if (diff > 0) return 2; // 锐角
		else return 3; // 钝角
	}
};