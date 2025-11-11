#ifndef ADMIN_H
#define ADMIN_H

#include <string>
#include "movie.h"

int DocPhimTuFile(const std::string &tenFile, Movie dsPhim[]);
void GhiFileMovies(Movie dsPhim[], int soLuong);
bool ThemPhim(Movie dsPhim[], int &soLuong);
void XoaPhim(Movie dsPhim[], int &soLuong);
void AdminFlow(Movie dsPhim[], int &soLuong, Ticket dsVe[], int soVe);
bool DangNhapAdmin();

#endif
