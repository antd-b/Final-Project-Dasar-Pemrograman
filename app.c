#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <conio.h>

// FINAL PROJECT DASAR PEMROGRAMAN
// !! program ini dirancang untuk windows karena adanya penggunaan library conio.h untuk getch() !!
// !! nomor urut data dapat berubah setelah di sort yang dipanggil setelah ada penambahan data atau perubahan data !!

// Tampilan menu dan selection dengan highlight '>' serta navigasi melalui arrow keys atau menekan T/U/H/L/K
int pilih() {
	char *pilihan[5] = {"Tambah Data (T)", "Ubah Data (U)", "Hapus Data (H)", "Tampilkan Data (L)", "Keluar (K)"};
	int selection = 0;
	while (1) {
		system("cls");
		printf("SISTEM PENGELOLAAN INVENTORI TOKO BANGUNAN\n");
		printf("----------------------------------------------\n");
		printf("PILIHAN\n");
		printf("----------------------------------------------\n");
		for (int i = 0; i < 5; i++) {
			if (i == selection) printf(">%s\n", pilihan[i]);
			else printf(" %s\n", pilihan[i]);
		}
		printf("----------------------------------------------\n");
		int c = getch();
		if (c == 0 || c == 224) {
			c = getch();
			if (c == 72) selection = (selection + 4) % 5;
			else if (c == 80) selection = (selection + 1) % 5;
		}
		else if (c == 13) return selection;
		else {
			if (c == 't' || c == 'T') return 0;
			else if (c == 'u' || c == 'U') return 1;
			else if (c == 'h' || c == 'H') return 2;
			else if (c == 'l' || c == 'L') return 3;
			else if (c == 'k' || c == 'K') return 4;
		}
	}
}

// Cek first occurence dari nama yang di pass ke parameter fungsi
int adaNama(char *s) {
	FILE *read = fopen("menu.txt", "r");
	if (read == NULL) return 0;
	int lines = 0;
	char line[405];
	while (fscanf(read, " %400[^\n]", line) != EOF) {
		char *k = strtok(line, "|");
		char *nama = strtok(NULL, "|");
		char *d = strtok(NULL, "|");
		char *h = strtok(NULL, "\n");
		if (!k || !nama || !d || !h) continue;
		if (_stricmp(nama, s) == 0) {
			fclose(read);
			return lines + 1;
		}
		lines++;
	}
	fclose(read);
	return 0;
}

// Mengecek adanya duplikat dengan bantuan fungsi adaNama()
void checkDuplicates() {
	FILE *menu = fopen("menu.txt", "r");
	if (menu == NULL) return;
	char line[405];
	int lines = 0, duplicate = 0;
	while (fscanf(menu, " %400[^\n]", line) != EOF) {
		char *k = strtok(line, "|");
		char *n = strtok(NULL, "|");
		char *d = strtok(NULL, "|");
		char *h = strtok(NULL, "\r\n");
		if (!k || !n || !d || !h) continue;
		lines++;
		int first = adaNama(n);
		if (first != lines) {
			printf("WARNING! Duplikat '%s' di baris %d (data pertama di baris %d)\n", n, lines, first);
			duplicate = 1;
		}
	}
	fclose(menu);
	if (duplicate) {
		printf("Tekan tombol (backspace) untuk kembali ke menu\n");
		while (1) {
			int c = getch();
			if (c == 8) break;
		}
	}
}

// print harga dengan format Rp. xxx,xxx
void printharga(char *s) {
	printf("Rp. ");
	int len = strlen(s);
	for (int i = 0; s[i] != '\0'; i++) {
		printf("%c", s[i]);
		len--;
		if (len % 3 == 0 && len > 0) printf(",");
	}
}

// pengecekan input harga yang valid (tidak boleh ada leading 0s atau karakter selain angka)
int hargavalid(char *s) {
	if (s[0] < '1' || s[0] > '9') return 0;
	for (int i = 1; s[i] != '\0'; i++) {
		if (s[i] < '0' || s[i] > '9') return 0;
	}
	return 1;
}

// normalisasi format kelompok (huruf pertama uppercase, sisanya lowercase)
void normalize(char *s) {
	for (int i = 0; s[i] != '\0'; i++) {
		char base;
		if (s[i] >= 'A' && s[i] <= 'Z') base = 'A';
		else base = 'a';
		if (!i) s[i] = s[i] - base + 'A';
		else s[i] = s[i] - base + 'a';
	}
}

// sorting bedasarkan kelompok dan urutan awal sebelum di sort
void sort() {
	FILE *tmp = fopen("temp.txt", "w");
	char *klp[5] = {"Semen", "Cat", "Keramik", "Sanitasi", "Elektronik"};
	for (int i = 0; i < 5; i++) {
		FILE *menu = fopen("menu.txt", "r");
		if (menu == NULL) {
			fclose(tmp);
			remove("temp.txt");
			return;
		}
		char line[405];
		while (fscanf(menu, "  %400[^\n]", line) != EOF) {
			char *kelompok = strtok(line, "|");
			char *nama = strtok(NULL, "|");
			char *deskripsi = strtok(NULL, "|");
			char *h = strtok(NULL, "|");
			if (!kelompok || !nama || !deskripsi || !h) continue;
			int harga = atoi(h);
			if (_stricmp(kelompok, klp[i]) != 0) continue;
			else if (strcmp(kelompok, klp[i]) != 0) normalize(kelompok);
			fprintf(tmp, "%s|%s|%s|%d\n", kelompok, nama, deskripsi, harga);
		}
		fclose(menu);
	}
	fclose(tmp);
	remove("menu.txt");
	rename("temp.txt", "menu.txt");
}

// fungsi untuk menambahkan record data
void tambah() {
	printf("1. Semen\n2. Cat\n3. Keramik\n4. Sanitasi\n5. Elektronik\n6. Batal\n");
	printf("Input kelompok menu baru >> ");
	char in, kelompok[15];
	scanf(" %c", &in);
	if (in == '1') strcpy(kelompok, "Semen");
	else if (in == '2') strcpy(kelompok, "Cat");
	else if (in == '3') strcpy(kelompok, "Keramik");
	else if (in == '4') strcpy(kelompok, "Sanitasi");
	else if (in == '5') strcpy(kelompok, "Elektronik");
	else if (in == '6') return;
	else {
		printf("Opsi tidak valid\n");
		return;
	}
	char nama[35];
	printf("Input nama menu baru >> ");
	scanf(" %30[^\n]", nama);
	int x = adaNama(nama);
	if (x) {
		printf("Nama %s sudah ada di baris %d, perbarui atau hapus terlebih dahulu\n", nama, x);
		return;
	}
	if (strchr(nama, '|')) {
		printf("Nama tidak boleh mengandung '|'\n");
		return;
	}
	char deskripsi[75];
	printf("Input deskripsi menu baru >> ");
	scanf(" %70[^\n]", deskripsi);
	if (strchr(deskripsi, '|')) {
		printf("Deskripsi tidak boleh mengandung '|'\n");
		return;
	}
	char harga[15];
	printf("Input harga menu baru >> ");
	scanf(" %9s", harga);
	if (!hargavalid(harga)) {
		printf("Harga tidak valid\n");
		return;
	}
	FILE *menu = fopen("menu.txt", "a");
	if (menu == NULL) {
		printf("File tidak dapat dibuka\n");
		return;
	}
	fprintf(menu, "%s|%s|%s|%s\n", kelompok, nama, deskripsi, harga);
	printf("Data berhasil ditambahkan\n");
	fclose(menu);
	sort();
}

// funngsi untuk update existing data
void update() {
	FILE *tmp = fopen("temp.txt", "w");
	FILE *menu = fopen("menu.txt", "r");
	if (menu == NULL) {
		fclose(tmp);
		remove("temp.txt");
		return;
	}
	char line[405];
	printf("1. Query bedasarkan nomor urut\n2. Query bedasarkan nama\n3. Keluar\n");
	printf("Pilih opsi query pembaruan data (1/2/3) >> ");
	char query[35], choice;
	int q;
	scanf(" %c", &choice);
	if (choice == '1') {
		printf("Nomor urut >> ");
		scanf( "%d", &q);
	}
	else if (choice == '2') {
		printf("Nama >> ");
		scanf(" %30[^\n]", query);
	}
	else if (choice == '3') {
		fclose(tmp);
		fclose(menu);
		return;
	}
	else {
		printf("Opsi tidak valid\n");
		fclose(tmp);
		fclose(menu);
		return;
	}
	int edited = 0, found = 0, sorted = 1;
	int lines = 0;
	while (fscanf(menu, " %400[^\n]", line) != EOF) {
		char *k = strtok(line, "|");
		char *n = strtok(NULL, "|");
		char *d = strtok(NULL, "|");
		char *h = strtok(NULL, "\n");
		if (!k || !n || !d || !h) continue;
		int harga = atoi(h);
		char kelompok[25], nama[35], deskripsi[75];
		strcpy(kelompok, k);
		strcpy(nama, n);
		strcpy(deskripsi, d);
		if (choice == '1' && lines+1 == q) {
			found = 1;
			printf("Kelompok: %s\n", k);
			printf("Nama: %s\n", n);
			printf("Deskripsi %s\n", d);
			printf("Harga: ");
			printharga(h);
			printf("\n");
			printf("Nomor urut %d ditemukan. Apakah anda ingin memperbarui baris ini? (y/n) >> ", q);
		}
		else if (choice == '2' && _stricmp(nama, query) == 0) {
			found = 1;
			printf("Kelompok: %s\n", k);
			printf("Nama: %s\n", n);
			printf("Deskripsi %s\n", d);
			printf("Harga: ");
			printharga(h);
			printf("\n");
			printf("Nama %s ditemukan. Apakah anda yakin memperbarui baris ini? (y/n) >> ", query);
		}
		if (choice == '1' && lines+1 == q || choice == '2' && _stricmp(nama, query) == 0) {
			char a;
			scanf(" %c", &a);
			if (a == 'y' || a == 'Y') {
				printf("1. Semen\n2. Cat\n3. Keramik\n4. Sanitasi\n5. Elektronik\n");
				printf("Input kelompok menu baru ('-' untuk tidak memperbarui) >> ");
				char in;
				scanf(" %c", &in);
				if (in == '1') strcpy(kelompok, "Semen");
				else if (in == '2') strcpy(kelompok, "Cat");
				else if (in == '3') strcpy(kelompok, "Keramik");
				else if (in == '4') strcpy(kelompok, "Sanitasi");
				else if (in == '5') strcpy(kelompok, "Elektronik");
				else if (in != '-') {
					printf("Opsi tidak valid\n");
					fclose(menu);
					fclose(tmp);
					remove("temp.txt");
					return;
				}
				if (in != '-' && strcmp(k, kelompok) != 0) {
					edited = 1;
					sorted = 0;
				}
				char temp[105];
				printf("Nama baru ('-' untuk tidak memperbarui) >> ");
				scanf(" %30[^\n]", temp);
				if (strcmp(temp, "-") != 0) {
					if (strchr(temp, '|')) {
						printf("Nama tidak boleh mengandung '|', data tidak diperbarui\n");
						fclose(tmp);
						fclose(menu);
						remove("temp.txt");
						return;
					}
					int x = adaNama(temp);
					if (x && x != lines+1) {
						printf("Nama %s sudah ada di baris %d, perbarui atau hapus terlebih dahulu\n", temp, x);
						fclose(menu);
						fclose(tmp);
						remove("temp.txt");
						return;
					}
					else {
						strcpy(nama, temp);
						edited = 1;
					}
				}
				printf("Deskripsi baru ('-' untuk tidak memperbarui) >> ");
				scanf(" %70[^\n]", temp);
				if (strcmp(temp, "-") != 0) {
					if (strchr(temp, '|')) {
						printf("Deskripsi tidak boleh mengandung '|', data tidak diperbarui\n");
						fclose(tmp);
						fclose(menu);
						remove("temp.txt");
						return;
					}
					else {
						edited = 1;
						strcpy(deskripsi, temp);
					}
				}
				printf("Harga baru ('-' untuk tidak memperbarui) >> ");
				scanf(" %9s", temp);
				if (strcmp(temp, "-") != 0) {
					if (!hargavalid(temp)) {
						printf("Harga tidak valid, data tidak diperbarui\n");
						fclose(tmp);
						fclose(menu);
						remove("temp.txt");
						return;
					}
					else {
						edited = 1;
						harga = atoi(temp);
					}
				}
			}
			else if (a != 'n' && a != 'N') printf("Input tidak valid. Baris tidak diperbarui\n");
		}
		fprintf(tmp, "%s|%s|%s|%d\n", kelompok, nama, deskripsi, harga);
		lines++;
	}
	fclose(menu);
	fclose(tmp);
	if (!found) {
		printf("Baris tidak ditemukan\n");
		remove("temp.txt");
	}
	else if (!edited) {
		remove("temp.txt");
		printf("Tidak ada baris yang diperbarui\n");
	}
	else {
		remove("menu.txt");
		rename("temp.txt", "menu.txt");
		printf("Baris berhasil diperbarui\n");
	}
	if (!sorted) sort();
}

// fungsi untuk menghapus data
void hapus() {
	FILE *tmp = fopen("temp.txt", "w");
	FILE *menu = fopen("menu.txt", "r");
	if (menu == NULL) {
		fclose(tmp);
		remove("temp.txt");
		return;
	}
	char line[405];
	printf("1. Query bedasarkan nomor urut\n2. Query bedasarkan nama\n3. Keluar\n");
	printf("Pilih opsi query penghapusan data (1/2/3) >> ");
	char query[35], choice;
	int q;
	scanf(" %c", &choice);
	if (choice == '1') {
		printf("Nomor urut >> ");
		scanf( "%d", &q);
	}
	else if (choice == '2') {
		printf("Nama >> ");
		scanf(" %30[^\n]", query);
	}
	else if (choice == '3') {
		fclose(tmp);
		fclose(menu);
		return;
	}
	else {
		printf("Opsi tidak valid\n");
		fclose(tmp);
		fclose(menu);
		return;
	}
	int erased = 0, found = 0;
	int lines = 0;
	while (fscanf(menu, " %400[^\n]", line) != EOF) {
		char *kelompok = strtok(line, "|");
		char *nama = strtok(NULL, "|");
		char *deskripsi = strtok(NULL, "|");
		char *h = strtok(NULL, "\n");
		if (!kelompok || !nama || !deskripsi || !h) continue;
		int harga = atoi(h);
		if (choice == '1' && lines+1 == q) {
			found = 1;
			printf("Kelompok: %s\n", kelompok);
			printf("Nama: %s\n", nama);
			printf("Deskripsi %s\n", deskripsi);
			printf("Harga: ");
			printharga(h);
			printf("\n");
			printf("Nomor urut %d ditemukan. Apakah anda yakin menghapus baris ini? (y/n) >> ", q);
			char a;
			scanf(" %c", &a);
			if (a == 'y' || a == 'Y') {
				erased = 1;
				lines++;
				continue;
			}
			else if (a != 'n' && a != 'N') printf("Input tidak valid. Baris tidak dihapus\n");
		}
		if (choice == '2' && _stricmp(nama, query) == 0) {
			found = 1;
			printf("Kelompok: %s\n", kelompok);
			printf("Nama: %s\n", nama);
			printf("Deskripsi %s\n", deskripsi);
			printf("Harga: ");
			printharga(h);
			printf("\n");
			printf("Nama %s ditemukan. Apakah anda yakin menghapus baris ini? (y/n) >> ", query);
			char a;
			scanf(" %c", &a);
			if (a == 'y' || a == 'Y') {
				erased = 1;
				lines++;
				continue;
			}
			else if (a != 'N' && a != 'n') printf("Input tidak valid. Baris tidak dihapus\n");
		}
		fprintf(tmp, "%s|%s|%s|%d\n", kelompok, nama, deskripsi, harga);
		lines++;
	}
	fclose(menu);
	fclose(tmp);
	if (!found) {
		printf("Baris tidak ditemukan\n");
		remove("temp.txt");
	}
	else if (!erased) {
		remove("temp.txt");
		printf("Tidak ada baris yang dihapus\n");
	}
	else {
		remove("menu.txt");
		rename("temp.txt", "menu.txt");
		printf("Baris berhasil dihapus\n");
	}
}

// fungsi untuk menampilkan data
void tampil() {
	int lines = 0;
	char line[405];
	printf("%-10s %-12s %-32s %-72s %-12s\n", "NOMOR", "KELOMPOK", "NAMA", "DESKRIPSI", "HARGA");
	printf("---------------------------------------------------------------------------------------------------------------------------------------------------\n");
	FILE *menu = fopen("menu.txt", "r");
	if (menu == NULL) return;
	while (fscanf(menu, " %400[^\n]", line) != EOF) {
		char *kelompok = strtok(line, "|");
		char *nama = strtok(NULL, "|");
		char *deskripsi = strtok(NULL, "|");
		char *h = strtok(NULL, "\n");
		if (!kelompok || !nama || !deskripsi || !h) continue;
		printf("%-10d %-12s %-32s %-72s ", lines+1, kelompok, nama, deskripsi);
		printharga(h);
		printf("\n");
		lines++;
	} 
	fclose(menu);
	printf("---------------------------------------------------------------------------------------------------------------------------------------------------\n");
	printf("Menampilkan %d baris\n", lines);
}

int main() {
	sort();
	checkDuplicates();
	while (1) {
		FILE *f = fopen("menu.txt", "r");
		if (f == NULL) {
			printf("File menu tidak ditemukan\n");
			printf("Exiting...");
			return 404;
		}
		fclose(f);
		int opt = pilih();
		system("cls");
		if (opt == 0) tambah();
		else if (opt == 1) update();
		else if (opt == 2) hapus();
		else if (opt == 3) tampil();
		else if (opt == 4) {
			printf("Exiting...");
			return 0;
		}
		printf("Tekan tombol (backspace) untuk kembali ke menu\n");
		while (1) {
			int c = getch();
			if (c == 8) break;
		}
	}
}
