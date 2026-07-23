#include<graphics.h>
extern "C" int kbhit(void);   // manual declaration - fixes "kbhit not declared" on some SDL_bgi builds
#include<cstdio>
#include<cstdlib>
#include<ctime>
/* NOTE (Linux / SDL_bgi build):
   conio.h and dos.h are NOT used here because SDL_bgi's graphics.h
   already provides kbhit(), getch(), and delay() itself.
   sound()/nosound() (PC speaker) are not supported by SDL_bgi,
   so the ambulance siren is now a purely VISUAL flashing-light effect. */

/* =========================================================
   SMART TRAFFIC MANAGEMENT SYSTEM  —  C++ (Class Based)
   Turbo C++ / BGI Graphics
   ========================================================= */

class TrafficSystem
{
private:
    // Basic animation state
    int cloudX, birdX;
    int car1, car2;

    int mode;         // 0 = Day , 1 = Night
    int trafficLight; // 0 = STOP , 1 = READY , 2 = GO   (renamed from 'signal' to avoid <csignal> clash)
    int timer;
    int divider;

    // Advanced feature state
    int vehicleCount;
    int phaseTimer;
    int greenDuration;
    int density;
    int countdown;

    int fog;
    int weatherTimer;

    int emergency;
    int ambX;

    int pedY;
    int flip;

    int gd, gm;

public:
    // ---------------- Constructor: initial values ----------------
    TrafficSystem()
    {
        cloudX = 0;
        birdX = 0;
        car1 = 0;
        car2 = -280;

        mode = 0;
        trafficLight = 0;
        timer = 0;
        divider = 0;

        vehicleCount = 0;
        phaseTimer = 0;
        greenDuration = 120;
        density = 50;
        countdown = 4;

        fog = 0;
        weatherTimer = 0;

        emergency = 0;
        ambX = -300;

        pedY = 325;
        flip = 0;

        gd = DETECT;
        gm = 0;
    }

    // ---------------- Public entry point ----------------
    void run()
    {
        srand((unsigned int)time(0));
        initgraph(&gd, &gm, (char*)"");
        sdlbgifast();   // fast/double-buffered mode - removes flicker during animation

        while (!kbhit())
        {
            renderFrame();
            delay(40);
            updateState();
        }

        showEndScreen();
    }

private:
    // ================= DRAWING METHODS =================

    void drawStars()
    {
        putpixel(80, 40, WHITE);
        putpixel(120, 70, WHITE);
        putpixel(170, 50, WHITE);
        putpixel(240, 35, WHITE);
        putpixel(300, 60, WHITE);
        putpixel(380, 25, WHITE);
        putpixel(450, 70, WHITE);
        putpixel(520, 45, WHITE);
        putpixel(600, 55, WHITE);
    }

    void drawSky()
    {
        if (mode == 0)
        {
            setbkcolor(CYAN);
            cleardevice();

            setcolor(YELLOW);
            setfillstyle(SOLID_FILL, YELLOW);
            circle(70, 60, 30);
            floodfill(70, 60, YELLOW);

            line(70, 10, 70, 0);
            line(70, 110, 70, 120);
            line(20, 60, 0, 60);
            line(120, 60, 140, 60);

            line(40, 30, 20, 10);
            line(100, 30, 120, 10);

            line(40, 90, 20, 110);
            line(100, 90, 120, 110);
        }
        else
        {
            setbkcolor(BLUE);
            cleardevice();

            setcolor(WHITE);
            setfillstyle(SOLID_FILL, WHITE);

            circle(70, 60, 25);
            floodfill(70, 60, WHITE);

            drawStars();
        }
    }

    void drawCloud()
    {
        setcolor(WHITE);

        circle(120 + cloudX, 70, 18);
        circle(140 + cloudX, 60, 20);
        circle(160 + cloudX, 70, 18);

        circle(350 + cloudX, 80, 18);
        circle(370 + cloudX, 70, 20);
        circle(390 + cloudX, 80, 18);
    }

    void drawBird()
    {
        setcolor(BLACK);

        arc(50 + birdX, 70, 0, 180, 10);
        arc(70 + birdX, 70, 0, 180, 10);

        arc(150 + birdX, 90, 0, 180, 10);
        arc(170 + birdX, 90, 0, 180, 10);
    }

    void drawFog()
    {
        int y;

        setcolor(LIGHTGRAY);
        setlinestyle(DOTTED_LINE, 0, NORM_WIDTH);

        for (y = 20; y < 340; y += 6)
        {
            line(0, y, 640, y);
        }

        setlinestyle(SOLID_LINE, 0, NORM_WIDTH);

        setcolor(WHITE);
        outtextxy(260, 10, (char*)"FOG WARNING: LOW VISIBILITY");
    }

    void drawRoad()
    {
        int i;

        setcolor(GREEN);
        setfillstyle(SOLID_FILL, GREEN);
        bar(0, 300, 640, 340);

        setcolor(DARKGRAY);
        setfillstyle(SOLID_FILL, DARKGRAY);
        bar(0, 340, 640, 430);

        setcolor(WHITE);
        for (i = -divider; i < 640; i += 40)
        {
            line(i, 385, i + 20, 385);
        }

        setfillstyle(SOLID_FILL, WHITE);
        for (i = 420; i <= 520; i += 20)
        {
            bar(i, 340, i + 10, 430);
        }
    }

    void drawSpeedSign()
    {
        setcolor(RED);
        setfillstyle(SOLID_FILL, WHITE);
        circle(250, 318, 14);
        floodfill(250, 318, RED);

        setcolor(BLACK);
        outtextxy(242, 312, (char*)"40");
    }

    void drawHouse()
    {
        setcolor(WHITE);

        rectangle(20, 160, 170, 300);

        line(20, 160, 95, 90);
        line(95, 90, 170, 160);

        rectangle(80, 220, 110, 300);
        circle(105, 260, 2);

        rectangle(35, 180, 65, 210);
        line(50, 180, 50, 210);
        line(35, 195, 65, 195);

        rectangle(125, 180, 155, 210);
        line(140, 180, 140, 210);
        line(125, 195, 155, 195);
    }

    void drawTrees()
    {
        int x;

        for (x = 90; x <= 500; x += 140)
        {
            setcolor(BROWN);
            setfillstyle(SOLID_FILL, BROWN);
            bar(x, 220, x + 20, 300);

            setcolor(GREEN);
            setfillstyle(SOLID_FILL, GREEN);

            circle(x + 10, 185, 30);
            floodfill(x + 10, 185, GREEN);

            circle(x - 15, 205, 25);
            floodfill(x - 15, 205, GREEN);

            circle(x + 35, 205, 25);
            floodfill(x + 35, 205, GREEN);
        }
    }

    void drawBuildings()
    {
        int x;

        for (x = 430; x <= 570; x += 70)
        {
            setcolor(LIGHTGRAY);

            rectangle(x, 120, x + 50, 300);
            line(x + 25, 120, x + 25, 300);

            line(x, 170, x + 50, 170);
            line(x, 220, x + 50, 220);
            line(x, 270, x + 50, 270);
        }
    }

    void drawTrafficSignal()
    {
        char buf[10];

        setcolor(WHITE);
        line(560, 120, 560, 340);

        rectangle(535, 80, 585, 200);

        circle(560, 105, 10);
        circle(560, 140, 10);
        circle(560, 175, 10);

        if (trafficLight == 0)
        {
            setfillstyle(SOLID_FILL, RED);
            floodfill(560, 105, WHITE);
            outtextxy(520, 220, (char*)"STOP");
        }
        else if (trafficLight == 1)
        {
            setfillstyle(SOLID_FILL, YELLOW);
            floodfill(560, 140, WHITE);
            outtextxy(515, 220, (char*)"READY");
        }
        else
        {
            setfillstyle(SOLID_FILL, GREEN);
            floodfill(560, 175, WHITE);
            outtextxy(530, 220, (char*)"GO");
        }

        setcolor(WHITE);
        rectangle(548, 205, 572, 225);
        setfillstyle(SOLID_FILL, BLACK);
        bar(549, 206, 571, 224);

        setcolor(RED);
        sprintf(buf, "%d", countdown);
        outtextxy(555, 210, buf);
    }

    void drawPedestrianSignal()
    {
        setcolor(WHITE);
        rectangle(400, 250, 420, 300);

        if (trafficLight == 0)
        {
            setcolor(GREEN);
            circle(410, 262, 3);
            line(410, 266, 410, 280);
            line(410, 270, 404, 276);
            line(410, 270, 416, 265);
            line(410, 280, 404, 290);
            line(410, 280, 416, 290);
        }
        else
        {
            setcolor(RED);
            circle(410, 262, 3);
            line(410, 266, 410, 285);
            line(404, 272, 416, 272);
            line(410, 285, 404, 295);
            line(410, 285, 416, 295);
        }
    }

    void drawPedestrian()
    {
        setcolor(YELLOW);

        if (trafficLight == 0)
        {
            pedY += 2;

            if (pedY > 420)
                pedY = 325;

            circle(470, pedY, 4);
            line(470, pedY + 4, 470, pedY + 20);

            if (flip)
            {
                line(470, pedY + 8, 462, pedY + 15);
                line(470, pedY + 8, 478, pedY + 15);
                line(470, pedY + 20, 462, pedY + 32);
                line(470, pedY + 20, 478, pedY + 32);
            }
            else
            {
                line(470, pedY + 8, 478, pedY + 15);
                line(470, pedY + 8, 462, pedY + 15);
                line(470, pedY + 20, 478, pedY + 32);
                line(470, pedY + 20, 462, pedY + 32);
            }
        }
        else
        {
            pedY = 325;
        }
    }

    void drawCar(int x)
    {
        setcolor(WHITE);

        rectangle(80 + x, 250, 250 + x, 300);

        line(110 + x, 250, 140 + x, 220);
        line(140 + x, 220, 200 + x, 220);
        line(200 + x, 220, 230 + x, 250);

        rectangle(145 + x, 225, 195 + x, 245);

        line(170 + x, 220, 170 + x, 300);

        setcolor(BLACK);
        circle(120 + x, 300, 18);
        circle(210 + x, 300, 18);
        circle(120 + x, 300, 5);
        circle(210 + x, 300, 5);

        line(120 + x, 282, 120 + x, 318);
        line(102 + x, 300, 138 + x, 300);

        line(210 + x, 282, 210 + x, 318);
        line(192 + x, 300, 228 + x, 300);

        setcolor(YELLOW);
        circle(248 + x, 270, 3);

        setcolor(RED);
        circle(82 + x, 270, 3);

        if (mode == 1)
        {
            setcolor(YELLOW);
            line(250 + x, 265, 320 + x, 255);
            line(250 + x, 275, 320 + x, 285);
        }
    }

    void drawAmbulance(int x)
    {
        setcolor(WHITE);
        setfillstyle(SOLID_FILL, WHITE);
        bar(80 + x, 250, 250 + x, 300);
        rectangle(80 + x, 250, 250 + x, 300);

        line(110 + x, 250, 140 + x, 220);
        line(140 + x, 220, 200 + x, 220);
        line(200 + x, 220, 230 + x, 250);

        setcolor(RED);
        rectangle(150 + x, 225, 190 + x, 245);
        line(160 + x, 235, 180 + x, 235);
        line(170 + x, 225, 170 + x, 245);

        setcolor(BLACK);
        circle(120 + x, 300, 18);
        circle(210 + x, 300, 18);
        circle(120 + x, 300, 5);
        circle(210 + x, 300, 5);

        if (flip)
        {
            setcolor(RED);
            setfillstyle(SOLID_FILL, RED);
            bar(150 + x, 213, 167 + x, 222);
        }
        else
        {
            setcolor(LIGHTBLUE);
            setfillstyle(SOLID_FILL, LIGHTBLUE);
            bar(167 + x, 213, 184 + x, 222);
        }

        setcolor(RED);
        outtextxy(90 + x, 255, (char*)"AMBULANCE");
    }

    void drawRain()
    {
        int i;

        setcolor(LIGHTCYAN);

        for (i = 0; i < 640; i += 20)
        {
            line(i, 0, i - 8, 15);
            line(i + 30, 35, i + 22, 50);
            line(i + 50, 80, i + 42, 95);
            line(i + 70, 120, i + 62, 135);
            line(i + 90, 170, i + 82, 185);
        }
    }

    void drawStatsPanel()
    {
        char buf[60];

        setcolor(WHITE);
        rectangle(5, 434, 300, 478);

        sprintf(buf, "Vehicles Passed: %d", vehicleCount);
        outtextxy(10, 438, buf);

        sprintf(buf, "Traffic Density: %d%%", density);
        outtextxy(10, 452, buf);

        setcolor(WHITE);
        rectangle(150, 452, 250, 460);

        if (density > 70)
            setfillstyle(SOLID_FILL, RED);
        else if (density > 40)
            setfillstyle(SOLID_FILL, YELLOW);
        else
            setfillstyle(SOLID_FILL, GREEN);

        bar(151, 453, 150 + density, 459);

        setcolor(WHITE);
        if (fog)
            outtextxy(10, 466, (char*)"Weather: FOGGY");
        else if (mode == 1)
            outtextxy(10, 466, (char*)"Weather: NIGHT");
        else
            outtextxy(10, 466, (char*)"Weather: CLEAR DAY");

        if (emergency)
        {
            setcolor(RED);
            outtextxy(180, 466, (char*)"EMERGENCY!");
        }
    }

    void drawTitleBar()
    {
        setcolor(WHITE);
        rectangle(160, 5, 480, 30);
        outtextxy(180, 15, (char*)"SMART TRAFFIC MANAGEMENT SYSTEM");
    }

    // ================= FRAME RENDER =================

    void renderFrame()
    {
        drawSky();
        drawCloud();
        drawBird();
        drawBuildings();
        drawHouse();
        drawTrees();
        drawRoad();
        drawSpeedSign();
        drawTrafficSignal();
        drawPedestrianSignal();
        drawPedestrian();
        drawCar(car1);
        drawCar(car2);

        if (emergency)
            drawAmbulance(ambX);

        if (mode == 1)
            drawRain();

        if (fog)
            drawFog();

        drawStatsPanel();
        drawTitleBar();
        refresh();   // required in fast mode - pushes the drawn frame to the screen
    }

    // ================= STATE UPDATE (per frame) =================

    void updateState()
    {
        flip = (timer / 5) % 2;

        updateCars();
        updateBackgroundAnimation();
        updateEmergency();
        updateSignalPhase();
        updateWeather();
    }

    void updateCars()
    {
        if (trafficLight == 0)
        {
            if (car1 < 280)
                car1 += 2;
        }
        else if (trafficLight == 1)
        {
            car1 += 1;
        }
        else
        {
            car1 += 4;
        }

        car2 += 3;

        if (car1 > 700)
        {
            car1 = -250;
            vehicleCount++;
        }

        if (car2 > 700)
        {
            car2 = -450;
            vehicleCount++;
        }
    }

    void updateBackgroundAnimation()
    {
        cloudX++;
        if (cloudX > 700)
            cloudX = -200;

        birdX += 2;
        if (birdX > 700)
            birdX = -200;

        divider += 5;
        if (divider > 40)
            divider = 0;
    }

    void updateEmergency()
    {
        if (!emergency && random(1500) == 7)
        {
            emergency = 1;
            ambX = -300;
        }

        if (emergency)
        {
            ambX += 5;

            // Siren is visual-only here (flashing lights in drawAmbulance).
            // sound()/nosound() removed - not supported by SDL_bgi on Linux.

            if (ambX > 750)
                emergency = 0;
        }
    }

    void updateSignalPhase()
    {
        int remaining;

        phaseTimer++;

        if (emergency)
        {
            trafficLight = 2;
            remaining = greenDuration;
        }
        else
        {
            if (trafficLight == 0)
            {
                remaining = 100 - phaseTimer;
                if (phaseTimer >= 100)
                {
                    trafficLight = 1;
                    phaseTimer = 0;
                }
            }
            else if (trafficLight == 1)
            {
                remaining = 40 - phaseTimer;
                if (phaseTimer >= 40)
                {
                    trafficLight = 2;
                    phaseTimer = 0;
                }
            }
            else
            {
                remaining = greenDuration - phaseTimer;
                if (phaseTimer >= greenDuration)
                {
                    trafficLight = 0;
                    phaseTimer = 0;
                    density = random(100) + 1;
                    greenDuration = 80 + density;
                }
            }
        }

        if (remaining < 0)
            remaining = 0;

        countdown = remaining / 25 + 1;
    }

    void updateWeather()
    {
        timer++;
        weatherTimer++;

        if (timer > 700)
        {
            mode = !mode;
            timer = 0;
        }

        if (weatherTimer > 900)
        {
            fog = !fog;
            weatherTimer = 0;
        }
    }

    void showEndScreen()
    {
        cleardevice();

        settextstyle(DEFAULT_FONT, HORIZ_DIR, 3);

        outtextxy(130, 180, (char*)"THANK YOU");
        outtextxy(70, 240, (char*)"SMART TRAFFIC MANAGEMENT SYSTEM");

        getch();
        closegraph();
    }
};

// ================= MAIN =================

int main()
{
    TrafficSystem simulation;
    simulation.run();
    return 0;
}
