#include <iostream>
#include <string>
#include"Lei.h"
using namespace std;

// 一卡通用户类
class CardUser {
public:
	string userId; // 账户ID
	string userName; // 用户名
	double balance; // 余额
	// 构造函数
	CardUser(string id = "", string name = "", double bal = 0) {
		userId = id;
		userName = name;
		balance = bal;
	}
};

// 一卡通管理系统类
class CardSystem {
private:
	CardUser* users; // 动态数组存储用户
	int userCount; // 用户数量
public:
	// 初始化系统
	CardSystem(int count = 0) {
		userCount = count;
		users = new CardUser[userCount]; // 动态分配内存
	}
	// 录入用户信息
	void inputUsers() {
		for (int i = 0; i < userCount; i++) {
			cout << "请输入第" << i + 1 << "个用户信息：" << endl;
			cout << "账户ID：";
			cin >> users[i].userId;
			cout << "用户名：";
			cin >> users[i].userName;
			cout << "初始余额：";
			cin >> users[i].balance;
			cout << endl;
		}
	}
	// 充值功能
	bool recharge(string userId, double amount) {
		if (amount <= 0) return false;
		for (int i = 0; i < userCount; i++) {
			if (users[i].userId == userId) {
				users[i].balance += amount;
				return true;
			}
		}
		return false; // 未找到用户
	}
	// 消费功能
	bool consume(string userId, double amount) {
		if (amount <= 0) return false;
		for (int i = 0; i < userCount; i++) {
			if (users[i].userId == userId && users[i].balance >= amount) {
				users[i].balance -= amount;
				return true;
			}
		}
		return false; // 未找到用户或余额不足
	}
	// 查询余额
	double queryBalance(string userId) {
		for (int i = 0; i < userCount; i++) {
			if (users[i].userId == userId) {
				return users[i].balance;
			}
		}
		return -1; // 未找到用户
	}
	// 输出报表
	void printReport() {
		cout << "\n===== 高校一卡通消费报表 =====" << endl;
		cout << "账户ID\t\t用户名\t\t当前余额" << endl;
		for (int i = 0; i < userCount; i++) {
			cout << users[i].userId << "\t\t" << users[i].userName << "\t\t" << users[i].balance << endl;
		}
		cout << "==============================" << endl;
	}
	// 销毁动态数组（释放内存）
	void destroyCards() {
		delete[] users;
		users = nullptr;
		userCount = 0;
	}
};

// 系统测试主函数
int main() {
	int initCount;
	cout << "请输入初始用户数量：";
	cin >> initCount;

	CardSystem system(initCount);
	system.inputUsers();

	int choice;
	string userId;
	double amount;
	while (true) {
		cout << "\n===== 高校一卡通管理系统 =====" << endl;
		cout << "1. 充值  2. 消费  3. 查询余额  4. 打印报表  5. 退出" << endl;
		cout << "请选择功能（1-5）：";
		cin >> choice;

		switch (choice) {
		case 1:
			cout << "输入账户ID：";
			cin >> userId;
			cout << "输入充值金额：";
			cin >> amount;
			if (system.recharge(userId, amount)) cout << "充值成功！" << endl;
			else cout << "充值失败（金额无效或用户不存在）！" << endl;
			break;
		case 2:
			cout << "输入账户ID：";
			cin >> userId;
			cout << "输入消费金额：";
			cin >> amount;
			if (system.consume(userId, amount)) cout << "消费成功！" << endl;
			else cout << "消费失败（金额无效、用户不存在或余额不足）！" << endl;
			break;
		case 3:
			cout << "输入账户ID：";
			cin >> userId;
			amount = system.queryBalance(userId);
			if (amount != -1) cout << "账户余额：" << amount << endl;
			else cout << "用户不存在！" << endl;
			break;
		case 4:
			system.printReport();
			break;
		case 5:
			system.destroyCards();
			cout << "系统退出，感谢使用！" << endl;
			return 0;
		default:
			cout << "输入错误，请重新选择！" << endl;
		}
	}
}