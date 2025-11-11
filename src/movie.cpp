#include <iostream>
#include <string>   
#include <iomanip>
#include <cstdlib>
#include <ctime>
#include "movie.h"
using namespace std;

// ==================================================
// ========== NGƯỜI 1 – DANH SÁCH PHIM ==============
// ==================================================

// ----------------------------
// HIỂN THỊ DANH SÁCH PHIM
// ----------------------------
void HienThiDanhSachPhim(Movie dsPhim[], int soLuong) {
    cout << "\n===== DANH SACH PHIM =====\n";
    // Header
    cout << left << setw(5)  << "STT"
         << setw(10) << "MaPhim"
         << setw(25) << "TenPhim"
         << setw(10) << "GioBatDau"
         << setw(10) << "ThoiLuong"
         << setw(10) << "GiaVe" << endl;

    cout << string(70, '=') << endl;

    for (int i = 0; i < soLuong; i++) {
        cout << left << setw(5)  << i+1
             << setw(10) << dsPhim[i].maPhim
             << setw(25) << dsPhim[i].tenPhim
             << setw(10) << dsPhim[i].gioChieu
             << setw(10) << dsPhim[i].thoiLuongPhim
             << setw(10) << dsPhim[i].giaVe << endl;
    }
}



// ==================================================
// CHUYỂN GIỜ "HH:MM" SANG PHÚT TỪ 00:00
// ==================================================
int GioSangPhut(const string &gioStr) {
    int h, m;
    sscanf(gioStr.c_str(), "%d:%d", &h, &m);
    return h * 60 + m;
}

// ==================================================
// KIỂM TRA XUNG ĐỘT THỜI GIAN PHIM
// ==================================================
bool KiemTraXungDot(const Movie dsPhim[], int soLuong, const Movie &pMoi) {
    int startMoi = GioSangPhut(pMoi.gioChieu);
    int endMoi   = startMoi + pMoi.thoiLuongPhim;

    for (int i = 0; i < soLuong; i++) {
        int start = GioSangPhut(dsPhim[i].gioChieu);
        int end   = start + dsPhim[i].thoiLuongPhim;

        // Xung đột nếu khoảng thời gian giao nhau
        if (startMoi < end && endMoi > start) {
            cout << "Xung dot thoi gian voi phim: "
                 << dsPhim[i].tenPhim << " (" << dsPhim[i].gioChieu
                 << " - ket thuc luc " << (end / 60) << ":"
                 << setw(2) << setfill('0') << (end % 60) << ")\n";
            return true;
        }
    }
    return false;
}


// ==================================================
// ========== NGƯỜI 2 – SƠ ĐỒ & GỢI Ý GHẾ ===========
// ==================================================

// ----------------------------
// KHỞI TẠO TOÀN BỘ GHẾ VỀ TRẠNG THÁI MẶC ĐỊNH ('O')
// ----------------------------
void KhoiTaoGhe(Movie &m, char fill) {
    for (int r = 0; r < ROWS; r++)
        for (int c = 0; c < COLS; c++)
            m.ghe[r][c] = fill; // tất cả ghế mặc định là 'O'
}


// ----------------------------
// HIỂN THỊ SƠ ĐỒ GHẾ CỦA MỘT PHIM
// ----------------------------
void HienThiSoDoGhe(Movie& phim) {
    cout << "\n===== SO DO GHE =====\n";
    cout << "    ";
    for (int c = 0; c < COLS; c++) cout << c+1 << "  ";
    cout << "\n   " << string(COLS*3, '-') << "\n";

    for (int r = 0; r < ROWS; r++) {
        cout << char('A' + r) << " | ";
        for (int c = 0; c < COLS; c++)
            cout << phim.ghe[r][c] << "  ";
        cout << "\n";
    }
}

// ==================================================
// ĐẶT NGẪU NHIÊN GHẾ 'X' MINH HỌA
// ==================================================
void DatNgauNhienGhe(Movie &phim, int soLuong) {
    int datDuoc = 0;

    // đảm bảo số ghế <= tổng ghế
    if (soLuong > ROWS*COLS) soLuong = ROWS*COLS;

    while (datDuoc < soLuong) {
        int r = rand() % ROWS;
        int c = rand() % COLS;
        if (phim.ghe[r][c] == 'O') {  // chỉ gán ghế trống
            phim.ghe[r][c] = 'X';     // gán đúng ký tự
            datDuoc++;
        }
    }
}

