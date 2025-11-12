#include <sl.h>
#include <cstdlib>
#include <ctime>
#include <vector>
#include <cmath>

struct Bullet {
    float x, y;
    bool active;
};

int main()
{
    slWindow(600, 800, "Space Ship", false);

    int spaceship = slLoadTexture("D:/assets/assets/spaceship.png");
    int background = slLoadTexture("D:/assets/assets/background.jpg");
    int asteroid = slLoadTexture("D:/assets/assets/asteroid.png");

    // posisi pesawat
    float posX = 300.0f;
    float posY = 100.0f;

    // posisi asteroid
    float asteroidX = 300.0f;
    float asteroidY = 850.0f;

    // daftar peluru
    std::vector<Bullet> bullets;

    int score = 0;

    srand((unsigned int)time(NULL));


    while (!slShouldClose())
    {
        // latar belakang
        slSetBackColor(0, 0, 0);
        slSprite(background, 300, 400, 600, 800);

        // kontrol pesawat
        if (slGetKey(SL_KEY_RIGHT))
            posX += 4;
        if (slGetKey(SL_KEY_LEFT))
            posX -= 4;
        if (slGetKey(SL_KEY_UP))
            posY += 4;
        if (slGetKey(SL_KEY_DOWN))
            posY -= 4;

        // batas layar pesawat
        if (posX < 32) posX = 32;
        if (posX > 568) posX = 568;
        if (posY < 32) posY = 32;
        if (posY > 768) posY = 768;

        // buat peluru saat tekan spasi
        if (slGetKey(' '))
        {
            Bullet b;
            b.x = posX;
            b.y = posY + 40; // sedikit di atas pesawat
            b.active = true;
            bullets.push_back(b);
        }

        // update & gambar peluru
        for (auto& b : bullets)
        {
            if (b.active)
            {
                b.y += 8; // kecepatan peluru
                slRectangleFill(b.x, b.y, 4, 12); // gambar peluru

                // hapus peluru di luar layar
                if (b.y > 820)
                    b.active = false;

                // cek tabrakan dengan asteroid
                if (fabs(b.x - asteroidX) < 32 && fabs(b.y - asteroidY) < 32)
                {
                    b.active = false;
                    asteroidY = 850;
                    asteroidX = (float)(rand() % (600 - 64) + 32);
                }
            }
        }

        // gerakan asteroid
        asteroidY -= 3;

        // reset asteroid jika keluar layar
        if (asteroidY < -40)
        {
            asteroidY = 850;
            asteroidX = (float)(rand() % (600 - 64) + 32);
        }

        // gambar pesawat & asteroid
        slSprite(spaceship, posX, posY, 64, 63);
        slSprite(asteroid, asteroidX, asteroidY, 64, 64);

        slRender();
    }

    slClose();
    return 0;
}
