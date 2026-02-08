#include<SFML/Graphics.hpp>
#include<time.h>
#include<iostream>
using namespace sf;

struct point {
	int x, y;
};

int main() {
	RenderWindow app(VideoMode(800, 1000), "Doole Game");


	app.setFramerateLimit(60);//设置帧率

	Texture t1, t2, t3;//创建纹理对象

	t1.loadFromFile("D:/desktop/zijie/doodle-jump/picture/backgroup.png");//加载背景纹理
	t2.loadFromFile("D:/desktop/zijie/doodle-jump/picture/platform.png");//加载平台纹理
	t3.loadFromFile("D:/desktop/zijie/doodle-jump/picture/doodle.png");//加载角色纹理

	Sprite sBackground(t1), sPlat(t2), sPers(t3);//创建精灵对象

	sBackground.setScale(6.f, 6.f);//设置背景缩放

	sPers.setScale(0.5f, 0.5f);//设置角色缩放
	

	point plat[20];//平台坐标数组


	//随机生成平台坐标
	for (int i = 0; i < 10; i++) {
		plat[i].x = rand() % 800;
		plat[i].y = rand() % 800;
	}

	int x = 400, y = 500;//角色初始坐标
	float dx = 0, dy = 0;//角色速度
	int h = 200;
	while (app.isOpen()) {


		Event e;


		while (app.pollEvent(e)) {
			if (e.type == Event::Closed)
				app.close();
			
		}
		if (Keyboard::isKeyPressed(Keyboard::Left)) {
			x -= 5;//按下左键时角色向左移动
		}
		else if (Keyboard::isKeyPressed(Keyboard::Right)) {
			x += 5;//按下右键时角色向右移动
		}
		
		
		

		dy += 0.2;//重力加速度
		y += dy;//更新角色垂直位置

		if (y < h) {
			for(int i=0;i<10;i++){
				y = h;//当角色上升到一定高度时固定角色位置
				plat[i].y = plat[i].y - dy;//平台随角色上升而下降
				if (plat[i].y > 1000) {
					plat[i].y = 0;//当平台掉落到屏幕底部时重新生成在屏幕顶部
					plat[i].x = rand() % 800;//随机生成平台横坐标
				}
			}
		}
		if (y > 1000) {
			dy = -15;//角色掉落到屏幕底部时反弹
		}
		for(int i=0;i<10;i++){
			if((x+50>plat[i].x)&&(x<plat[i].x+68)&&(y+70>plat[i].y)&&(y+70<plat[i].y+14)&&(dy>0)){
				dy=-15;//角色与平台碰撞时反弹
			}
		}

		sPers.setPosition(x, y);//更新角色位置
		
		app.draw(sBackground);//绘制背景
		app.draw(sPers);//绘制角色
		//绘制平台
		for (int i = 0; i < 10; i++) {
			sPlat.setPosition(plat[i].x, plat[i].y);
			app.draw(sPlat);
		}

		

		app.display();

	}
}