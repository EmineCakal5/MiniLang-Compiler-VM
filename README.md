MiniLang Compiler & Virtual Machine
MiniLang, C dili kullanılarak geliştirilmiş, uçtan uca çalışan bir derleyici (compiler) ve sanal makine (virtual machine) projesidir. Bu proje; kaynak kodun taranmasından (lexing), anlamlandırılmasına (parsing), semantik kontrolüne ve nihayetinde özel bir bytecode üretilip sanal makinede çalıştırılmasına kadar olan tüm süreçleri kapsar.

🚀 Özellikler (Features)
Lexical Analysis: Flex kullanılarak kaynak kodun token'lara ayrılması.

Syntax Analysis: Bison kullanılarak Soyut Sözdizimi Ağacı (AST) oluşturulması.

Semantic Analysis: Değişken tanımlama kontrolleri, kapsam (scope) yönetimi ve tip denetimi.

Bytecode Generation: Kaynak kodun, düşük seviyeli sanal makine talimatlarına (instructions) dönüştürülmesi.

Virtual Machine (VM): Üretilen bytecode'u yığın tabanlı (stack-based) bir mimaride çalıştıran çalışma zamanı ortamı.

🛠 Kullanılan Teknolojiler (Tech Stack)
C: Çekirdek programlama dili.

Flex: Lexical Analyzer Generator.

Bison: Parser Generator.

Make: Derleme ve otomasyon süreci.

📂 Dosya Yapısı (File Structure)
Plaintext

├── src/
│   ├── ast.c / ast.h          # AST (Abstract Syntax Tree) yapıları
│   ├── lexer.l                # Flex kuralları (Lexical rules)
│   ├── parser.y               # Bison kuralları (Grammar rules)
│   ├── sem/                   # Semantik analiz ve Sembol tablosu
│   │   ├── sema.c             # Semantic analyzer
│   │   └── symbol.c           # Symbol table management
│   ├── cg/                    # Code Generation & VM
│   │   ├── codegen.c          # Bytecode üretici
│   │   └── vm.c               # Sanal Makine (Bytecode executor)
│   └── main.c                 # Giriş noktası
├── Makefile                   # Derleme komutları
└── test.minilang              # Örnek MiniLang kodu
⚙️ Kurulum ve Çalıştırma (Build & Run)
Ön Koşullar
Sisteminizde gcc, flex, bison ve make yüklü olmalıdır.

1. Projeyi Derleyin
Terminali proje klasöründe açın ve şu komutu girin:

Bash

make
2. Örnek Bir Kodu Çalıştırın
Derleme bittikten sonra test.minilang dosyasını şu şekilde çalıştırabilirsiniz:

Bash

./minilang test.minilang
Veya doğrudan make üzerinden çalıştırmak için:

Bash

make run
📝 Örnek MiniLang Kodu
Projenin desteklediği örnek bir sözdizimi:

C

int x = 10;
int y = 20;
int result;

if (x < y) {
    result = x + y;
} else {
    result = x - y;
}

print(result);