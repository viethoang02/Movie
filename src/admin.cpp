#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include "movie.h"
using namespace std;

// ===== DANG NHAP ADMIN =====
bool DangNhapAdmin() {
    const string USERNAME = "admin";
    const string PASSWORD = "123";

    string taiKhoan;
    string matKhau;

    // Vòng lặp nhập tài khoản
    do {
        cout << "\n===== DANG NHAP ADMIN =====\n";
        cout << "Tai khoan: ";
        cin >> taiKhoan;
        if (taiKhoan != USERNAME) {
            cout << "Sai tai khoan! Vui long nhap lai.\n";
        }
    } while (taiKhoan != USERNAME);

    // Vòng lặp nhập mật khẩu
    do {
        cout << "Mat khau: ";
        cin >> matKhau;
        if (matKhau != PASSWORD) {
            cout << "Sai mat khau! Vui long nhap lai.\n";
        }
    } while (matKhau != PASSWORD);

    cout << "Dang nhap thanh cong!\n";
    return true;
}


// ===============================
// NGƯỜI 1 – ADMIN: THÊM / XÓA PHIM
// ===============================

// DOC FILE MOVIES
int DocPhimTuFile(const string &tenFile, Movie dsPhim[]) {
    ifstream fin(tenFile);
    if (!fin) {
        cerr << "Khong the mo file: " << tenFile << endl;
        return 0;
    }

    string line;
    int soLuong = 0;

    // Bỏ qua header nếu có
    if (!getline(fin, line)) return 0;

    while (getline(fin, line)) {
        if (line.empty()) continue;

        stringstream ss(line);
        string ma, ten, gio, thoiLuongStr, giaStr;

        if (!getline(ss, ma, '|')) continue;
        if (!getline(ss, ten, '|')) continue;
        if (!getline(ss, gio, '|')) continue;
        if (!getline(ss, thoiLuongStr, '|')) continue;
        if (!getline(ss, giaStr, '|')) continue;

        dsPhim[soLuong].maPhim = ma;
        dsPhim[soLuong].tenPhim = ten;
        dsPhim[soLuong].gioChieu = gio;
        dsPhim[soLuong].thoiLuongPhim = stoi(thoiLuongStr);
        dsPhim[soLuong].giaVe = stoi(giaStr);

        soLuong++;
    }

    fin.close();
    return soLuong;
}





// GHI FILE MOVIES
void GhiFileMovies(Movie dsPhim[], int soLuong) {
    ofstream f("data/films.txt");
    if (!f) {
        cout << "Khong mo duoc file data/films.txt de ghi!\n";
        return;
    }

    // Ghi header
    f << "MaPhim|TenPhim|GioBatDau|ThoiLuong|GiaVe\n";

    // Ghi dữ liệu phim
    for (int i = 0; i < soLuong; i++) {
        f << dsPhim[i].maPhim << "|"
          << dsPhim[i].tenPhim << "|"
          << dsPhim[i].gioChieu << "|"
          << dsPhim[i].thoiLuongPhim << "|"
          << dsPhim[i].giaVe << "\n";
    }
    f.close();
}




// ===== THÊM PHIM =====
bool ThemPhim(Movie dsPhim[], int &soLuong) {
    cout << "\n=== THEM PHIM MOI ===\n";
    Movie m;

    cin.ignore();
    // Vòng lặp kiểm tra mã phim hợp lệ
    while (true) {
        cout << "Ma phim: ";
        getline(cin, m.maPhim);

        bool tonTai = false;
        for (int i = 0; i < soLuong; i++)
            if (dsPhim[i].maPhim == m.maPhim) {
                tonTai = true;
                break;
            }

        if (!tonTai) break; // mã hợp lệ
        cout << "Loi: Ma phim da ton tai! Vui long nhap lai.\n";
    }

    cout << "Ten phim: ";
    getline(cin, m.tenPhim);
    cout << "Gio chieu (HH:MM): ";
    getline(cin, m.gioChieu);
    cout << "Thoi luong phim (phut): ";
    cin >> m.thoiLuongPhim;
    cout << "Gia ve: ";
    cin >> m.giaVe;

    // Khởi tạo ghế 'O'
    for (int i = 0; i < ROWS; i++)
        for (int j = 0; j < COLS; j++)
            m.ghe[i][j] = 'O';

    // Kiểm tra xung đột
    if (KiemTraXungDot(dsPhim, soLuong, m)) {
        cout << "Loi: Thoi gian chieu bi trung voi phim khac!\n";
        return false;
    }

    dsPhim[soLuong++] = m;
    GhiFileMovies(dsPhim, soLuong);
    cout << "Da them phim thanh cong!\n";
    return true;
}



// ===== XÓA PHIM =====
void XoaPhim(Movie dsPhim[], int &soLuong) {
    string maPhim;
    cout << "\nNhap ma phim muon xoa: ";
    cin >> maPhim;
    for (int i = 0; i < soLuong; i++) {
        if (dsPhim[i].maPhim == maPhim) {
            char xacNhan;
            cout << "Ban co chac muon xoa phim nay? (Y/N): ";
            cin >> xacNhan;
            if (xacNhan == 'Y' || xacNhan == 'y') {
                for (int j = i; j < soLuong - 1; j++)
                    dsPhim[j] = dsPhim[j + 1];
                soLuong--;
                GhiFileMovies(dsPhim, soLuong);
                cout << "Da xoa phim!\n";
            }
            return;
        }
    }
    cout << "Khong tim thay ma phim!\n";
}
