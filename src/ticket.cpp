// ============================
// File: ticket.cpp
// Người 2 – Hiển thị phim & sơ đồ ghế
// ============================

#include <iostream>
#include <iomanip>
#include <sstream>
#include <vector>
#include <limits>
#include "movie.h"
#include "ticket.h"
using namespace std;

// ----------------------------
// TẠO MÃ VÉ TỰ ĐỘNG
// ----------------------------
string TaoMaVe(int soVe) {
    ostringstream oss;
    oss << "V" << setw(3) << setfill('0') << (soVe + 1);
    return oss.str();
}

// ----------------------------
// HIỂN THỊ SƠ ĐỒ GHẾ CỦA MỘT PHIM
// ----------------------------
void HienThiSoGhe(const Movie &m) {
    //cout << "So do ghe: " << m.tenPhim << " (" << m.maPhim << ")\n";
    for (int r = 0; r < ROWS; ++r) {
        cout << char('A' + r) << " ";
        for (int c = 0; c < COLS; ++c)
            cout << m.ghe[r][c] << " ";
        cout << "\n";
    }
}


// ==================================================
// ========== NGƯỜI 3 – ĐẶT & HỦY VÉ ================
// ==================================================

// ----------------------------
// NGƯỜI DÙNG CHỌN GHẾ
// ----------------------------
void ChonGhe(Movie& phim, int& hang, int& cot) {
    while (true) {
        char rowChar;
        cout << "Nhap vi tri ghe (hang A-E): ";
        cin >> rowChar;

        // Chuyển sang chữ hoa
        rowChar = toupper(rowChar);

        // Kiểm tra hợp lệ
        if (rowChar < 'A' || rowChar >= 'A' + ROWS) {
            cout << "Hang khong hop le. Vui long nhap A-" << char('A' + ROWS - 1) << ".\n";
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        hang = rowChar - 'A';  // chuyển ký tự sang index 0-ROWS-1

        cout << "Nhap vi tri ghe (cot 1-" << COLS << "): ";
        if (!(cin >> cot)) {
            cout << "Cot khong hop le! Vui long nhap so.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        cot -= 1;  // người dùng nhập 1..COLS, chuyển về 0..COLS-1

        // Kiểm tra giá trị cột hợp lệ
        if (cot < 0 || cot >= COLS) {
            cout << "Cot khong hop le. Vui long nhap lai.\n";
            continue;
        }

        // Kiểm tra ghế đã được đặt chưa
        if (phim.ghe[hang][cot] == 'X') {
            cout << "Ghe da duoc dat. Vui long chon ghe khac!\n";
            continue;
        }

        break; // Nhập hợp lệ → thoát vòng lặp
    }
}


// ----------------------------
// ĐẶT VÉ
// ----------------------------
void DatVe(Movie& phim, Ticket dsVe[], int& soVe, int hang, int cot) {
    if (phim.ghe[hang][cot] == 'O') {
        phim.ghe[hang][cot] = 'X';
        dsVe[soVe].maVe = TaoMaVe(soVe);
        dsVe[soVe].hang = hang;
        dsVe[soVe].cot = cot;
        soVe++;
        cout << "Dat ve thanh cong! Ma ve: " << dsVe[soVe-1].maVe << endl;
    }
}

// ----------------------------
// HỦY VÉ
// ----------------------------
void HuyVe(Ticket dsVe[], int& soVe, string maVe) {
    bool timThay = false;

    for (int i = 0; i < soVe; i++) {
        if (dsVe[i].maVe == maVe) {
            for (int j = i; j < soVe - 1; j++) {
                dsVe[j] = dsVe[j + 1];
            }
            soVe--;
            timThay = true;
            cout << "Huy ve thanh cong!\n";
            break;
        }
    }

    if (!timThay) {
        cout << "Khong tim thay co ma ve: " << maVe << endl;
    }
}

// ----------------------------
// HIỂN THỊ DANH SÁCH VÉ
// ----------------------------
void HienThiDanhSachVe(Ticket dsVe[], int soVe) {
    cout << "\n===== DANH SACH VE DA DUOC DAT =====\n";
    if (soVe == 0) {
        cout << "Chua co ve nao duoc dat\n";
        return;
    }

    for (int i = 0; i < soVe; i++) {
        cout << dsVe[i].maVe << " - (Hang " << dsVe[i].hang
             << ", Cot " << dsVe[i].cot << ")\n";
    }
}
