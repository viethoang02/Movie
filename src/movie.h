#include <iostream>
#include <vector>
#include <string>
using namespace std;

#ifndef MOVIE_H
#define MOVIE_H


// --- Bổ sung từ code Người 2 ---
const int ROWS = 5;
const int COLS = 5;
// -------------------------------

struct Movie {
    string maPhim;
    string tenPhim;
    string gioChieu; //"HH:MM"
    int thoiLuongPhim; // phút
    int giaVe;
    char ghe[ROWS][COLS];
};

// Hiển thị danh sách phim
void HienThiDanhSachPhim(Movie dsPhim[], int soLuong);

// Hiển thị sơ đồ ghế
void HienThiSoDoGhe(Movie& phim);

// Khởi tạo toàn bộ ghế thành trạng thái 'O'
void KhoiTaoGhe(Movie &m, char fill='O');

// Chuyển giờ "HH:MM" sang phút từ 00:00
int GioSangPhut(const string &gioStr);

// Kiểm tra xung đột thời gian chiếu phim
bool KiemTraXungDot(const Movie dsPhim[], int soLuong, const Movie &pMoi);

// Dat ngau nhien mot so ghe 'X' cho minh hoa
void DatNgauNhienGhe(Movie &phim, int soLuong);



#endif // MOVIE_H