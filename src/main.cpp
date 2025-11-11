#include <fstream>
#include <sstream>  
#include <iostream>
#include <vector>
#include <string>
#include <cstdlib>
#include <ctime>
using namespace std;

#include "movie.h"
#include "ticket.h"
#include "admin.h"


void UserFlow(Movie dsPhim[], int soLuongPhim, Ticket dsVe[], int& soVe) {
    //Hiển thị danh sách phim
    HienThiDanhSachPhim(dsPhim, soLuongPhim);

    int phimChon;
    do {
        cout << "\nChon phim ban muon dat ve (Nhap so thu tu): ";
        cin >> phimChon;

        if (phimChon < 1 || phimChon > soLuongPhim) {
            cout << "Phim khong hop le. Vui long chon lai!\n";
        }
    } while (phimChon < 1 || phimChon > soLuongPhim);

    phimChon--; // mảng bắt đầu từ 0

    //Hiển thị sơ đồ ghế của phim đã chọn
    HienThiSoDoGhe(dsPhim[phimChon]);
    
    //Cho khách chọn ghế
    int hang, cot;
    ChonGhe(dsPhim[phimChon], hang, cot);

    //Nhập tên khách hàng
    cin.ignore(); // xóa ký tự newline còn lại trong buffer
    string tenKhach;
    cout << "Nhap ten khach hang: ";
    getline(cin, tenKhach);

    //Đặt vé
    DatVe(dsPhim[phimChon], dsVe, soVe, hang, cot);

    // Lưu tên khách vào Ticket (cần thêm trường tênKhach trong struct Ticket)
    dsVe[soVe-1].tenKhach = tenKhach;

    // In thông tin vé vừa đặt
    cout << "\n=================== VE DA DAT ===================\n";
    cout << "Ma ve       : " << dsVe[soVe-1].maVe << "\n";
    cout << "Ten khach   : " << dsVe[soVe-1].tenKhach << "\n";
    cout << "Phim        : " << dsPhim[phimChon].tenPhim << "\n";
    cout << "Gio chieu   : " << dsPhim[phimChon].gioChieu << "\n";
    cout << "Thoi luong  : " << dsPhim[phimChon].thoiLuongPhim << " phut\n";
    cout << "Ghe         : " << char('A' + hang) << cot + 1 << "\n";
    cout << "================================================\n";


    //cout << "\n===== DANH SACH VE SAU KHI DAT =====\n";
    //HienThiDanhSachVe(dsVe, soVe);

    char xacNhan;
    cout << "\nBan co muon huy ve khong (y/n): ";
    cin >> xacNhan;
    if (xacNhan == 'y' || xacNhan == 'Y') {
        string maVe;
        cout << "Nhap ma ve can huy: ";
        cin >> maVe;
        HuyVe(dsVe, soVe, maVe);
    }
}


void AdminFlow(Movie dsPhim[], int &soLuong, Ticket dsVe[], int soVe) {
    // Hiển thị danh sách phim hiện tại khi mới vào Admin
    HienThiDanhSachPhim(dsPhim, soLuong);
    int choice;
    do {
        cout << "\n===== MENU ADMIN =====\n";
        cout << "1. Them phim\n";
        cout << "2. Xoa phim\n";
        cout << "0. Thoat\n";
        cout << "Chon: ";
        cin >> choice;
        switch (choice) {
            case 1: 
                if (ThemPhim(dsPhim, soLuong)) {
                    HienThiDanhSachPhim(dsPhim, soLuong); // chỉ hiển thị nếu thêm thành công
                }
                break;
            case 2: 
                XoaPhim(dsPhim, soLuong); 
                HienThiDanhSachPhim(dsPhim, soLuong); // Cập nhật danh sách
                break;
            case 0: cout << "Thoat menu admin.\n"; break;
            default: cout << "Lua chon khong hop le!\n"; break;
        }
    } while (choice != 0);
}
 


int main() {
    Movie dsPhim[100];
    Ticket dsVe[100];
    int soVe = 0;

     // Đọc phim từ file films.txt
    int soLuong = DocPhimTuFile("data/films.txt", dsPhim);
    if (soLuong == 0) {
        cout << "Khong co phim de hien thi. Ket thuc chuong trinh.\n";
        return 0;
    }
    
    // 2. Khởi tạo random ghế
    srand(time(0)); // seed random 1 lần duy nhất
    for (int i = 0; i < soLuong; i++) {
        KhoiTaoGhe(dsPhim[i]);        // tất cả ghế 'O'
        
        int soGheNgauNhien = 1 + rand() % 5; // 1–5 ghế ngẫu nhiên
        DatNgauNhienGhe(dsPhim[i], soGheNgauNhien);
    }

    int choice;
    do {
        cout << "\n --- Main Menu --- \n";
        cout << "1. User\n";
        cout << "2. Admin\n";
        cout << "3. Exit\n";
        cout << "Enter your choice: ";

        cin >> choice;

        switch(choice) {
            case 1:
                UserFlow(dsPhim, soLuong, dsVe, soVe);
                break;
            case 2:
                if (DangNhapAdmin()) {
                    AdminFlow(dsPhim, soLuong, dsVe, soVe);
                } else {
                    cout << "Khong the vao menu Admin.\n";
                }
                break;
            case 3:
                cout << "Exiting program.\n";
                choice = 0;
                break;
            default:
                cout << "Lua chon khong hop le.\n";
        }
    } while(choice !=0);

    getchar();
    getchar();
    getchar();
    return 0;
}