#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <conio.h>

// FINAL PROJECT DASAR PEMROGRAMAN
// !! program ini dirancang untuk windows karena adanya penggunaan library conio.h untuk getch() !!
// !! nomor urut data dapat berubah setelah di sort yang dipanggil setelah ada penambahan data atau perubahan data !!

typedef struct {
	char kelompok[15];
	char nama[35];
	char deskripsi[75];
	char harga[15];
} item;

item *data = NULL;
int dataCount = 0, dataCap = 0;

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
	for (int i = 0; i < dataCount; i++) if (_stricmp(s, data[i].nama) == 0) return i+1;
	return 0;
}

// Mengecek adanya duplikat dengan bantuan fungsi adaNama()
void checkDuplicates() {
	int duplicate = 0;

	for (int i = 0; i < dataCount; i++) {
		int x = adaNama(data[i].nama);
		if (x && x != i+1) {
			printf("WARNING! Ada duplikat nama %s di baris %d dan %d\n", data[i].nama, i+1, x);
			duplicate = 1;
		}
	}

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

// pengecekan input angka yang valid (tidak boleh ada leading 0s atau karakter selain angka)
int angkavalid(char *s) {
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
		else if (s[i] >= 'a' && s[i] <= 'z') base = 'a';
		else base = 0;

		if (!i) s[i] = s[i] - base + 'A';
		else s[i] = s[i] - base + 'a';
	}
}

// indeks grouping kelompoknya
int group(char *s) {
	char *klp[5] = {"Semen", "Cat", "Keramik", "Sanitasi", "Elektronik"};
	for (int i = 0; i < 5; i++) if (strcmp(s, klp[i]) == 0) return i+1;
	return 0;
}

// memasukkan data dari file kedalam program (array of struct item)
void init() {
	FILE *menu = fopen("menu.txt", "r");
	dataCap = 32;
	data = malloc(dataCap*sizeof(item));

	if (data == NULL) {
		printf("Gagal alokasi memori\n");
		exit(1);
	}
	
	if (menu == NULL) {
		printf("File tidak ditemukan\n");
		exit(1);
	}

	char line[405];

	while (fscanf(menu, "  %400[^\n]", line) != EOF) {
		char *kelompok = strtok(line, "|");
		char *nama = strtok(NULL, "|");
		char *deskripsi = strtok(NULL, "|");
		char *harga = strtok(NULL, "|");

		if (!kelompok || !nama || !deskripsi || !harga) continue;
		if (strlen(kelompok) > 10 || strlen(nama) > 30 || strlen(deskripsi) > 70 || strlen(harga) > 9) continue;
		if (!angkavalid(harga)) continue;
		normalize(kelompok);
		if (!group(kelompok)) continue; 

		if (dataCount + 1 > dataCap) {
			item *tmp = realloc(data, dataCap * 2 * sizeof(item));
			if (tmp == NULL) {
				printf("Memory tidak cukup\n");
				break;
			}
			data = tmp;
			dataCap *= 2;
		}

		strcpy(data[dataCount].nama, nama);
		strcpy(data[dataCount].deskripsi, deskripsi);
		strcpy(data[dataCount].harga, harga);
		strcpy(data[dataCount].kelompok, kelompok);
		dataCount++;
	}
	fclose(menu);
}

// sorting bedasarkan kelompok dan alphabetical order dari nama
void sort() {
	for (int i = 0; i < dataCount-1; i++) {
		int swapped = 0;
		for (int j = 0; j < dataCount-1-i; j++) {
			if (group(data[j].kelompok) > group(data[j+1].kelompok) || strcmp(data[j].kelompok, data[j+1].kelompok) == 0 && _stricmp(data[j].nama, data[j+1].nama) > 0) {
				item temp = data[j];
				data[j] = data[j+1];
				data[j+1] = temp;
				swapped = 1;
			}
		}
		if (!swapped) break;
	}
}

// menyimpan perubahan data di file
void save() {
	FILE *out = fopen("temp.txt", "w");
	if (out == NULL) {
		printf("Gagal menyimpan data ke file\n");
		free(data);
		exit(1);
	}

	for (int i = 0; i < dataCount; i++) fprintf(out, "%s|%s|%s|%s\n", data[i].kelompok, data[i].nama, data[i].deskripsi, data[i].harga);

	fclose(out);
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
	if (!angkavalid(harga)) {
		printf("Harga tidak valid\n");
		return;
	}

	if (dataCount + 1 > dataCap) {
		item *tmp = realloc(data, dataCap*2*sizeof(item));
		if (tmp == NULL) {
			printf("Gagal mengalokasikan memori, data baru tidak ditambahkan\n");
			return;
		}
		data = tmp;
		dataCap = dataCap*2;
	}

	strcpy(data[dataCount].kelompok, kelompok);
	strcpy(data[dataCount].nama, nama);
	strcpy(data[dataCount].deskripsi, deskripsi);
	strcpy(data[dataCount].harga, harga);
	dataCount++;

	sort();
	save(); 
	printf("Data berhasil ditambahkan\n");
}

// funngsi untuk update existing data
void update() {
	printf("1. Query bedasarkan nomor urut\n2. Query bedasarkan nama\n3. Keluar\n");
	printf("Pilih opsi query pembaruan data (1/2/3) >> ");

	char query[35], choice;
	int q, sorted = 1, edited = 0;
	scanf(" %c", &choice);

	if (choice == '1') {
		printf("Nomor urut >> ");
		scanf( " %5[^\n]", query);
		if (!angkavalid(query)) {
			printf("Nomor urut tidak valid\n");
			return;
		}
		q = atoi(query);
		if (q > dataCount) {
			printf("Nomor urut melebihi jumlah data\n");
			return;
		}
	}
	else if (choice == '2') {
		printf("Nama >> ");
		scanf(" %30[^\n]", query);
		q = adaNama(query);
		if (!q) {
			printf("Nama %s tidak ditemukan\n", query);
			return;
		}
	}
	else if (choice == '3') return;
	else {
		printf("Opsi tidak valid\n");
		return;
	}

	printf("Kelompok: %s\nNama: %s\nDeskripsi: %s\nHarga: ", data[q-1].kelompok, data[q-1].nama, data[q-1].deskripsi);
	printharga(data[q-1].harga);
	printf("\nData ditemukan! Apakah anda yakin memperbarui baris data ini? (y/n) >> ");

	char in, kelompok[15] = "-", nama[35], deskripsi[75], harga[15];
	scanf(" %c", &in);
	if (in == 'n' || in == 'N') return;
	else if (in != 'y' && in != 'Y') {
		printf("Input tidak valid, tidak ada baris data yang diperbarui\n");
		return;
	}

	printf("1. Semen\n2. Cat\n3. Keramik\n4. Sanitasi\n5. Elektronik\n");
	printf("Input kelompok menu baru ('-' untuk tidak memperbarui) >> ");

	scanf(" %c", &in);
	if (in == '1') strcpy(kelompok, "Semen");
	else if (in == '2') strcpy(kelompok, "Cat");
	else if (in == '3') strcpy(kelompok, "Keramik");
	else if (in == '4') strcpy(kelompok, "Sanitasi");
	else if (in == '5') strcpy(kelompok, "Elektronik");
	else if (in != '-') {
		printf("Opsi tidak valid\n");
		return;
	}

	printf("Input nama baru ('-' untuk tidak memperbarui) >> ");
	scanf(" %30[^\n]", nama);
	if (strcmp(nama, "-") != 0) {
		if (strchr(nama, '|')) {
			printf("Nama tidak boleh mengandung '|', data tidak diperbarui\n");
			return;
		}
		int x = adaNama(nama);
		if (x && x != q) {
			printf("Nama %s sudah ada di baris %d, perbarui atau hapus baris terlebih dahulu\n", nama, x);
			return;
		}
	}

	printf("Input deskripsi baru ('-' untuk tidak memperbarui) >> ");
	scanf(" %70[^\n]", deskripsi);
	if (strchr(deskripsi, '|')) {
		printf("Deskripsi tidak boleh mengandung '|', data tidak diperbarui\n");
		return;
	}

	printf("Input harga baru ('-' untuk tidak memperbarui) >> ");
	scanf(" %9s", harga);
	if (strcmp(harga, "-") != 0 && !angkavalid(harga)) {
		printf("Harga tidak valid, data tidak diperbarui\n");
		return;
	}

	if (strcmp(kelompok, "-") != 0 && strcmp(data[q-1].kelompok, kelompok) != 0) {
		strcpy(data[q-1].kelompok, kelompok);
		edited = 1;
		sorted = 0;
	}
	if (strcmp(nama, "-") != 0) {
		strcpy(data[q-1].nama, nama);
		edited = 1;
		sorted = 0;
	}
	if (strcmp(deskripsi, "-") != 0) {
		strcpy(data[q-1].deskripsi, deskripsi);
		edited = 1;
	}
	if (strcmp(harga, "-") != 0) {
		strcpy(data[q-1].harga, harga);
		edited = 1;
	}

	if (!sorted) sort();
	if (!edited) printf("Tidak ada data yang diperbarui\n");
	else {
		save(); 
		printf("Berhasil memperbarui data\n");
	}
}

// fungsi untuk menghapus data
void hapus() {
	printf("1. Query bedasarkan nomor urut\n2. Query bedasarkan nama\n3. Keluar\n");
	printf("Pilih opsi query penghapusan data (1/2/3) >> ");

	char query[35], choice;
	int q;
	scanf(" %c", &choice);

	if (choice == '1') {
		printf("Nomor urut >> ");
		scanf( " %5[^\n]", query);
	}
	else if (choice == '2') {
		printf("Nama >> ");
		scanf(" %30[^\n]", query);
	}
	else if (choice == '3') return;
	else {
		printf("Opsi tidak valid\n");
		return;
	}

	if (choice == '1') {

		if (!angkavalid(query)) {
			printf("Nomor urut tidak valid\n");
			return;
		}

		q = atoi(query);

		if (q > dataCount) {
			printf("Nomor urut melebihi jumlah data\n");
			return;
		}

		printf("Kelompok: %s\nNama: %s\nDeskripsi: %s\nHarga: ", data[q-1].kelompok, data[q-1].nama, data[q-1].deskripsi);
		printharga(data[q-1].harga);
		printf("\nData ditemukan! Apakah anda yakin menghapus baris data ini? (y/n) >> ");

		char in;
		scanf(" %c", &in);

		if (in == 'n' || in == 'N') return;
		else if (in != 'y' && in != 'Y') {
			printf("Input tidak valid, tidak ada baris data yang dihapus\n");
			return;
		}

		dataCount--;
		for (int i = q-1; i < dataCount; i++) data[i] = data[i+1];
	}

	else if (choice == '2') {
		int i;
		for (i = 0; i < dataCount; i++) if (_stricmp(query, data[i].nama) == 0) break;

		if (i == dataCount) {
			printf("Nama %s tidak ditemukan\n", query);
			return;
		}

		printf("Kelompok: %s\nNama: %s\nDeskripsi: %s\nHarga: ", data[i].kelompok, data[i].nama, data[i].deskripsi);
		printharga(data[i].harga);
		printf("\nData ditemukan! Apakah anda yakin menghapus baris data ini? (y/n) >> ");

		char in;
		scanf(" %c", &in);
		if (in == 'N' || in == 'n') return;
		else if (in != 'Y' && in != 'y') {
			printf("Input tidak valid, tidak ada baris data yang dihapus\n");
			return;
		}

		dataCount--;
		while (i < dataCount) {
			data[i] = data[i+1];
			i++;
		}
	}

	save();
	printf("Baris berhasil dihapus\n");
}

// fungsi untuk menampilkan data
void tampil() {
	int x = 0, pages = (dataCount+14)/15;

	while (1) {
		printf("%-10s %-12s %-32s %-72s %-12s\n", "NOMOR", "KELOMPOK", "NAMA", "DESKRIPSI", "HARGA");

		printf("---------------------------------------------------------------------------------------------------------------------------------------------------\n");
		for (int i = x*15; i < (x*15)+15 && i < dataCount; i++) {
			printf("%-10d %-12s %-32s %-72s ", i+1, data[i].kelompok, data[i].nama, data[i].deskripsi);
			printharga(data[i].harga);
			printf("\n");
		}
		printf("---------------------------------------------------------------------------------------------------------------------------------------------------\n");

		if (pages) printf("Halaman %d dari %d\n", x+1, pages);
		else printf("Halaman 0 dari 0 -- Tidak ada data\n");
		if (pages > 1) printf("Tekan arrow keys untuk navigasi halaman, atau (backspace) untuk kembali ke menu\n");
		else printf("Tekan (backspace) untuk kembali ke menu\n");
		while (1) {
			int c = getch();
			if (c == 8) return;
			if (c == 0 || c == 224) {
				c = getch();
				if (c == 77 && x + 1 < pages) {
					x++;
					break;
				}
				if (c == 75 && x - 1 >= 0) {
					x--;
					break;
				}
			}
		}
		system("cls");
	}
}

int main() {
	init();
	sort();
	checkDuplicates();

	while (1) {
		int opt = pilih();
		system("cls");

		if (opt == 0) tambah();
		else if (opt == 1) update();
		else if (opt == 2) hapus();
		else if (opt == 3) {
			tampil();
			continue;
		}
		else if (opt == 4) {
			printf("Exiting...");
			save();
			free(data);
			return 0;
		}

		printf("Tekan tombol (backspace) untuk kembali ke menu\n");
		while (1) {
			int c = getch();
			if (c == 8) break;
		}
	}
}