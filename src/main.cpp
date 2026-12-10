#include <string>

#include "olcConsoleGameEngine.h"

using namespace std;

class MatrixRain : public olcConsoleGameEngine
{
public:
    MatrixRain()
    {

    }

private:
    struct sStreamer
    {
        int nColumn = 0;
        float fPosition = 0.0f;
        float fSpeed = 10.0f;
        wstring sText;

    };

    void PrepareStreamer(sStreamer *s)
    {
        s->nColumn = rand() % ScreenWidth();
        s->fPosition = 0.0f;
        s->fSpeed = rand() % 40 + 5;

        s->sText.clear();

        int nStreamerLength = rand()% 80  + 10;
        for(int i = 0; i<nStreamerLength; i++)
             s->sText.append(1, RandomCharacter());


        //s->sText = L"ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    }

    wchar_t RandomCharacter()
    {
        return (wchar_t)(rand() % 0x1EF + 0X00C0);
        return (wchar_t)(rand() % 93 + 33); // ASCII
    }

    list<sStreamer> listStreamers;
    int nMaxStreamers = 300;

protected:
    virtual bool OnUserCreate()
   {
    for (int n = 0; n < nMaxStreamers; n++)
    {
        sStreamer s;
        PrepareStreamer(&s);
        listStreamers.push_back(s);
    }
    return true;
   }

   virtual bool OnUserUpdate(float FElapsedTime)
   {
    Fill(0, 0, ScreenWidth(), ScreenHeight(), PIXEL_SOLID, FG_BLACK);

    for (auto &s : listStreamers)
    {
        s.fPosition += s.fSpeed * FElapsedTime;

        for (int i = 0; i < s.sText.size(); i++)
        {

            short col = s.fSpeed < 15.0f ? FG_DARK_GREEN : FG_GREEN;

            if(i == 0)
                col = FG_WHITE;
            else
                if(i <= 3)
                    col = FG_GREY;

            int nCharIndex = (abs(i - (int)s.fPosition)) % s.sText.size();
            Draw(s.nColumn, (int)s.fPosition - i, s.sText[nCharIndex], col);
        }

        if(s.fPosition - s.sText.size()  >= ScreenHeight())
            PrepareStreamer(&s);
    }

    return true;
   }
   
};

int main()

{
    MatrixRain demo;
    demo.ConstructConsole(128, 80, 12, 12);
    demo.Start();

    return 0;
}