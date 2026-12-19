#include <sys/stat.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>

void print_desktop_entry() {
	char *home = getenv("HOME");
	char path1[512];
	snprintf(path1, sizeof(path1), "%s/.local/share/applications/spreadsheet.desktop", home);
	FILE *fp = fopen(path1, "w");

	fprintf(fp,
		"[Desktop Entry]\n"
		"Version=1.0\n"
		"Type=Application\n"
		"Name=Aronno's Mini Spreadsheet\n"
		"Comment=A cute spreadsheet application written in C and raylib\n"
		"Exec=%s/.local/bin/spreadsheet\n"
		"Path=%s/.local/bin\n"
		"Icon=applications-office\n"
		"Terminal=false\n"
		"Categories=Office;Spreadsheet;\n",
		home, home
	);

	fclose(fp);
}

void print_bash() {
	char *home = getenv("HOME");
	char path[512];
	snprintf(path, sizeof(path), "%s/.local/bin/spreadsheet", home);
	FILE *fp = fopen(path, "w");

	fprintf(fp,
		"#!/data/data/com.termux/files/usr/bin/bash\n"
		"\n"
		"cd \"$HOME/.local/bin\" || exit 1\n"
		"exec ./spreadsheet-bin \"$@\"\n"
	);

	fclose(fp);
	chmod(path, 0755);
}

int main(int argc, char *argv[]) {

	if (argc < 2) {
                printf("No arguments given\n");
        }
	if(strcmp(argv[1], "install") == 0) {
		system("grep -qxF 'export PATH=\"$HOME/.local/bin:$PATH\"' \"$HOME/.bashrc\" || echo 'export PATH=\"$HOME/.local/bin:$PATH\"' >> \"$HOME/.bashrc\"");

		system("mkdir -p \"$HOME/.local/bin\"");

		system("git clone https://github.com/bithekamandal8664-cpu/Spreadsheet-in-C");

		chdir("Spreadsheet-in-C");

		system("gcc spreadsheet.c -o spreadsheet -lraylib -lm");

		chdir(getenv("HOME"));

		system("cp -r \"$HOME/Spreadsheet-in-C/.\" \"$HOME/.local/bin/\"");

		system("mv ~/.local/bin/spreadsheet ~/.local/bin/spreadsheet-bin");

		print_bash();

		system("mkdir -p ~/.local/share/applications");

		print_desktop_entry();

	}
	else if (strcmp(argv[1], "uninstall") == 0) {
		if(remove("/data/data/com.termux/files/home/.local/bin/spreadsheet") == 0) {
			printf("Uninstalled successfully!\n");
		}
	}
	else if (strcmp(argv[1], "update") == 0) {
		if (system("cp ./version \"$HOME/.local/bin/version\"") == 0) {
			printf("Updated successfully!\n");
		}
		else {
			printf("update failed\n");
		}
	}
	if (strcmp(argv[1], "version") == 0) {
		printf("%s\n", argv[2]);
		printf("version = 0.2\n");
	}
	return 0;
}
