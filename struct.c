// Struct lồng nhau
/*
#include <stdio.h>
#include <string.h>

struct TacGia{
    char hoten[100];
    char quoctich[100];
};

typedef struct TacGia TacGia;

struct Sach{
    TacGia tg;
    char tensach[100];
    int giaban;
};

typedef struct Sach Sach;

int main(){
    Sach s;
    strcpy(s.tensach, "Hanh trinh vo dich WC 2022");
    s.giaban = 500000;
    strcpy(s.tg.hoten, "Lionel Messi");
    strcpy(s.tg.quoctich, "Argentina");
    printf("Thong tin sach : \n");
    printf("Tieu de : %s\n", s.tensach);
    printf("Ten tac gia : %s\n", s.tg.hoten);
    printf("Quoc tich tac gia : %s\n", s.tg.quoctich);
    printf("Gia ban : %dVND\n", s.giaban);
    return 0;
}
*/

// Struct lồng nhau với con trỏ
/*
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
struct TacGia{
    char hoten[100];
    char quoctich[100];
};
typedef struct TacGia TacGia;

struct Sach{
    TacGia *tg;
    char tensach[100];
    int giaban;
};

typedef struct Sach Sach;

int main(){
    Sach s;
    s.tg = (TacGia*) malloc (sizeof(TacGia));
    strcpy(s.tensach, "Hanh trinh vo dich WC 2022");
    s.giaban = 500000;
    strcpy(s.tg->hoten, "Lionel Messi");
    strcpy(s.tg->quoctich, "Argentina");
    printf("Thong tin sach : \n");
    printf("Tieu de : %s\n", s.tensach);
    printf("Ten tac gia : %s\n", s.tg->hoten);
    printf("Quoc tich tac gia : %s\n", s.tg->quoctich);
    printf("Gia ban : %dVND\n", s.giaban);
    free(s.tg);
    return 0;
}
*/

// Struct làm tham số cho hàm
/*
#include <stdio.h>
#include <string.h>

struct CauThu{
    char hoten[50];
    char clb[50];
    char quoctich[50];
    int banthang, kientao;
};

typedef struct CauThu CauThu;

CauThu nhap(){
    CauThu x;
    printf("Nhap ho ten : "); gets(x.hoten);
    printf("Nhap clb : "); gets(x.clb);
    printf("Quoc tich : "); gets(x.quoctich);
    printf("So ban thang, kien tao : ");
    scanf("%d%d", &x.banthang, &x.kientao);
    return x;
}

void xuat(CauThu x){
    printf("Thong tin cau thu : \n");
    printf("Ho ten : %s\n", x.hoten);
    printf("CLB : %s\n", x.clb);
    printf("Quoc tich : %s\n", x.quoctich);
    printf("Ban thang : %d, kien tao : %d\n", x.banthang, x.kientao);
}

int main(){
    CauThu s = nhap();
    xuat(s);
    return 0;
}
*/

// struct lồng nhau (TacGia trong Sach)
// sử dụng con trỏ và malloc cho TacGia
// truyền struct vào hàm cả theo giá trị và theo con trỏ
// giải phóng bộ nhớ

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct TacGia {
    char hoten[100];
    char quoctich[50];
} TacGia;

typedef struct Sach {
    TacGia *tg;           // nested struct via pointer (dynamic)
    char tensach[100];
    int giaban;
} Sach;

TacGia *taoTacGia(const char *hoten, const char *quoctich) {
    TacGia *t = malloc(sizeof *t);
    if (!t) return NULL;
    strncpy(t->hoten, hoten, sizeof t->hoten - 1); t->hoten[sizeof t->hoten - 1] = '\0';
    strncpy(t->quoctich, quoctich, sizeof t->quoctich - 1); t->quoctich[sizeof t->quoctich - 1] = '\0';
    return t;
}

Sach taoSach(const char *tensach, int giaban, TacGia *tg) {
    Sach s;
    s.tg = tg; // shallow copy of pointer
    strncpy(s.tensach, tensach, sizeof s.tensach - 1); s.tensach[sizeof s.tensach - 1] = '\0';
    s.giaban = giaban;
    return s;
}

void inSach_byValue(Sach s) { // nhận một bản sao (pointer tg vẫn trỏ tới cùng một TacGia)
    printf("By value -> Tieu de: %s\n", s.tensach);
    printf("By value -> Gia ban: %d VND\n", s.giaban);
    if (s.tg) printf("By value -> Tac gia: %s (%s)\n", s.tg->hoten, s.tg->quoctich);
}

void inSach_byPointer(const Sach *s) {
    printf("By ptr   -> Tieu de: %s\n", s->tensach);
    printf("By ptr   -> Gia ban: %d VND\n", s->giaban);
    if (s->tg) printf("By ptr   -> Tac gia: %s (%s)\n", s->tg->hoten, s->tg->quoctich);
}

int main(void) {
    TacGia *tg = taoTacGia("Lionel Messi", "Argentina");
    if (!tg) { perror("malloc"); return 1; }

    Sach s = taoSach("Hanh trinh vo dich WC 2022", 500000, tg);

    inSach_byValue(s);
    inSach_byPointer(&s);

    // Thay đổi tác giả thông qua con trỏ (cả hai hàm sẽ thấy thay đổi vì tg là con trỏ)
    strcpy(tg->hoten, "L. Messi");
    printf("\nSau khi thay doi ten tac gia:\n");
    inSach_byPointer(&s);

    free(tg); // giải phóng bộ nhớ đã cấp phát
    return 0;
}
