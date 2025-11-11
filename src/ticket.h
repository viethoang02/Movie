// ============================
// File: ticket.h
// Người 3 – Đặt & Hủy vé
// ============================

#ifndef TICKET_H
#define TICKET_H

#include <string>
#include "movie.h" // để dùng struct Movie

using namespace std;

// ----------------------------
// CẤU TRÚC VÉ
// ----------------------------
struct Ticket {
    string maVe;   // Mã vé
    string tenKhach; // Tên khách hàng
    int hang;      // Hàng ghế
    int cot;       // Cột ghế
};

// ----------------------------
// NGƯỜI 3 – CÁC HÀM CHÍNH
// ----------------------------

// Người dùng chọn ghế
void ChonGhe(Movie& phim, int& hang, int& cot);

// Đặt vé cho một phim cụ thể
void DatVe(Movie& phim, Ticket dsVe[], int& soVe, int hang, int cot);

// Hủy vé theo mã vé
void HuyVe(Ticket dsVe[], int& soVe, string maVe);

// Hiển thị danh sách vé đã đặt
void HienThiDanhSachVe(Ticket dsVe[], int soVe);

// Tạo mã vé tự động
string TaoMaVe(int soVe);

#endif
