#pragma once
#include <fstream>
#include <windows.h>

//최고 기록을 파일에서 읽고, 값이 0 이상 100만 이하일 때만 믿음
inline int LoadBestScore()
{
    std::ifstream record("best-score.txt");
    int best = 0;
    if (record >> best && best >= 0 && best <= 1000000)
        return best;
    return 0;
}

//임시 파일에 쓴 뒤 원본을 교체해, 저장 중 실패해도 이전 기록이 남음
inline bool SaveBestScore(int value)
{
    std::ofstream file("best-score.tmp", std::ios::trunc);
    file << value << '\n';
    file.close();
    return static_cast<bool>(file) && MoveFileExA("best-score.tmp",
        "best-score.txt",
        MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH);
}
