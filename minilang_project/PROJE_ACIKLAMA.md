# MiniLang Compiler - Proje Açıklaması

## 1. DİL SYNTAX'I VE LEXER (Tokenizer)

### 1.1 Dil Syntax Özellikleri

MiniLang basit, eğitim amaçlı bir programlama dilidir. Desteklediği özellikler:

**Veri Tipleri:**
- `int`: Tamsayılar (örn: 42, 100)
- `float`: Ondalıklı sayılar (örn: 3.14, 2.5)
- `string`: Metinler (örn: "Hello", "test")

**Anahtar Kelimeler (Keywords):**
- `if`, `else`: Koşul ifadeleri
- `while`, `for`: Döngüler
- `int`, `float`, `string`: Tip tanımlamaları
- `print`: Çıktı komutu
- `return`: Geri dönüş (syntax'ta var ama henüz implement edilmemiş)

**Operatörler:**
- Aritmetik: `+`, `-`, `*`, `/`
- Karşılaştırma: `==`, `!=`, `>`, `<`, `>=`, `<=`
- Atama: `=`

**Noktalama:**
- `;`: Statement sonu
- `{`, `}`: Blok başlangıç/bitiş
- `(`, `)`: Parantez
- `,`: Virgül

### 1.2 Lexer (Tokenizer) Açıklaması

**Lexer ne yapar?**
Lexer, kaynak kodunuzu okur ve karakter dizisini anlamlı token'lara (sözcüklere) ayırır.

**Kabul Ettiği Token'lar:**

✅ **DOĞRU INPUT ÖRNEKLERİ:**

1. **Keywords (Anahtar Kelimeler):**
   ```minilang
   if else while for int float string print return
   ```
   - Bunlar doğrudan token olarak tanınır

2. **Tam Sayılar:**
   ```minilang
   42
   100
   0
   ```
   - `[0-9]+` pattern'i ile eşleşir

3. **Ondalıklı Sayılar:**
   ```minilang
   3.14
   2.5
   0.1
   ```
   - `[0-9]+\.[0-9]+` pattern'i ile eşleşir

4. **String Literals:**
   ```minilang
   "Hello World"
   "test"
   ""
   ```
   - `\"[^\"]*\"` pattern'i ile eşleşir (tırnak içinde herhangi bir karakter)

5. **Identifiers (Değişken İsimleri):**
   ```minilang
   myVar
   _count
   temp1
   x
   ```
   - `[a-zA-Z_][a-zA-Z0-9_]*` pattern'i ile eşleşir
   - Harf veya alt çizgi ile başlar, sonra harf/rakam/alt çizgi gelebilir

6. **Operators:**
   ```minilang
   + - * / = == != > < >= <=
   ```

7. **Yorumlar:**
   ```minilang
   // Bu bir tek satır yorum
   /* Bu bir
      çok satırlı yorum */
   ```

❌ **HATALI INPUT ÖRNEKLERİ:**

1. **Geçersiz Identifier:**
   ```
   123abc  // Sayı ile başlayamaz
   my-var  // Tire (-) kabul edilmez
   ```

2. **Eksik Tırnak:**
   ```
   "Hello World   // Kapanış tırnağı yok
   ```

3. **Bilinmeyen Karakter:**
   ```
   @  // Bu karakter tanınmıyor, "Unknown token" hatası verir
   #  // Tanınmayan karakter
   ```

**Lexer Çalışma Mantığı:**
- Kaynak kodu soldan sağa okur
- En uzun eşleşmeyi tercih eder (ör: `>=` önce kontrol edilir, sonra `>`)
- Boşluklar, tab'lar ve newline'lar atlanır (whitespace)
- Her token bir tip (INT, FLOAT, ID, vs.) ve değer içerir

---

## 2. GRAMMAR VE PARSER

### 2.1 Grammar Türü

Bu projede **Context-Free Grammar (CFG)** kullanılmıştır. Parser, **LALR(1)** parsing algoritmasını kullanır (Bison tarafından otomatik oluşturulur).

### 2.2 Parser-Lexer Birlikte Çalışması

**Çalışma Akışı:**

1. **Lexer** karakterleri token'lara ayırır
2. **Parser** token'ları alır ve grammar kurallarına göre parse eder
3. Parser her kural için **semantic action** (kod bloğu) çalıştırır
4. Bu action'lar **AST (Abstract Syntax Tree)** düğümleri oluşturur

**Örnek Parse Süreci:**

```
Input: "print(5 + 10);"

1. Lexer token'ları üretir:
   PRINT -> print
   LPAREN -> (
   INT -> 5
   PLUS -> +
   INT -> 10
   RPAREN -> )
   SEMI -> ;

2. Parser grammar kurallarını uygular:
   expr -> additive
   additive -> additive PLUS multiplicative
   multiplicative -> unary
   unary -> primary
   primary -> INT (5)
   primary -> INT (10)
   stmt -> PRINT LPAREN expr RPAREN SEMI

3. AST oluşturulur:
   NODE_PRINT
     └─ NODE_BIN_OP ("+")
         ├─ NODE_INT_LITERAL (5)
         └─ NODE_INT_LITERAL (10)
```

### 2.3 Operator Precedence (Öncelik Sırası)

Parser'da operatör öncelikleri şu şekilde tanımlanmıştır:

```yacc
%left EQ NEQ          // En düşük öncelik (eşitlik)
%left LT GT LE GE     // Karşılaştırma
%left PLUS MINUS      // Toplama/Çıkarma
%left STAR SLASH      // Çarpma/Bölme (en yüksek)
%right UMINUS         // Unary minus (sağdan birleşimli)
```

**Örnek:**
```minilang
5 + 3 * 2  // Önce 3*2=6, sonra 5+6=11
(5 + 3) * 2  // Önce 5+3=8, sonra 8*2=16
```

### 2.4 Grammar Kuralları ve AST Üretimi

**Temel Grammar Yapısı:**

```yacc
program: stmtlist | KW_INT ID LBRACE stmtlist RBRACE
stmtlist: stmt | stmtlist stmt
stmt: vardecl | assign | print | if | while | for | block
expr: equality | relational | additive | multiplicative | unary | primary
```

**AST Üretimi:**

Her grammar kuralı, bir AST node'u oluşturan fonksiyon çağırır:

- `ast_int(5)` → NODE_INT_LITERAL
- `ast_binop("+", left, right)` → NODE_BIN_OP
- `ast_vardecl("int", "x", init)` → NODE_VAR_DECL
- `ast_print_stmt(expr)` → NODE_PRINT
- `ast_if(cond, then, else)` → NODE_IF

✅ **DOĞRU INPUT ÖRNEKLERİ:**

1. **Basit İfade:**
   ```minilang
   print(5 + 10);
   ```
   - Parser başarılı, AST oluşturulur

2. **Değişken Tanımlama:**
   ```minilang
   int x = 5;
   ```
   - `KW_INT ID opt_init SEMI` kuralı eşleşir

3. **Atama:**
   ```minilang
   x = 10;
   ```
   - `ID ASSIGN expr SEMI` kuralı eşleşir

4. **If-Else:**
   ```minilang
   if (x > 5) {
       print("Big");
   } else {
       print("Small");
   }
   ```
   - `IF LPAREN expr RPAREN block opt_else` kuralı eşleşir

5. **While Döngüsü:**
   ```minilang
   while (x < 10) {
       x = x + 1;
   }
   ```

6. **For Döngüsü:**
   ```minilang
   for (int i = 0; i < 10; i = i + 1) {
       print(i);
   }
   ```

❌ **HATALI INPUT ÖRNEKLERİ:**

1. **Eksik Noktalı Virgül:**
   ```minilang
   int x = 5    // SEMI eksik!
   ```
   - Parser hatası: "syntax error, unexpected end of file"

2. **Eksik Parantez:**
   ```minilang
   print(5 + 10;  // RPAREN eksik!
   ```
   - Parser hatası: "syntax error"

3. **Yanlış Operator Sırası:**
   ```minilang
   int x = 5 = 10;  // İki atama yan yana
   ```
   - Parser hatası: "syntax error"

4. **Eksik Süslü Parantez:**
   ```minilang
   if (x > 5) 
       print("Big");  // Block eksik, süslü parantez yok
   ```
   - Parser hatası: block bekleniyor

5. **Geçersiz Expression:**
   ```minilang
   int x = ;  // Expression eksik
   ```
   - Parser hatası: expr bekleniyor

---

## 3. AST (ABSTRACT SYNTAX TREE) ÜRETİMİ

### 3.1 AST Nedir?

AST, programın yapısal temsilidir. Parse ağacının daha kompakt bir versiyonudur ve sadece önemli bilgileri tutar (noktalı virgül, parantezler gibi syntax detayları tutulmaz).

### 3.2 AST Node Tipleri

```c
NODE_INT_LITERAL      // Tamsayı literal: 42
NODE_FLOAT_LITERAL    // Float literal: 3.14
NODE_STRING_LITERAL   // String literal: "hello"
NODE_IDENT            // Identifier: x, myVar
NODE_BIN_OP           // İkili operatör: +, -, *, /
NODE_UNARY_OP         // Tekli operatör: - (negatif)
NODE_ASSIGN           // Atama: x = 5
NODE_VAR_DECL         // Değişken tanımı: int x = 5
NODE_PRINT            // Print statement: print(expr)
NODE_IF               // If statement
NODE_WHILE            // While loop
NODE_FOR              // For loop
NODE_BLOCK            // Kod bloğu: { ... }
NODE_STMT_LIST        // Statement listesi
NODE_PROGRAM          // Program kökü
```

### 3.3 AST Yapısı

Her AST node'u şu bilgileri içerir:
- `kind`: Node tipi (yukarıdaki enum'dan)
- `inferred_type`: Semantic analiz sonrası tip bilgisi
- `op`: Operatör veya tip ismi
- `name`: Değişken ismi (varsa)
- `ival`, `fval`, `sval`: Değerler
- `left`, `right`, `third`, `body`, `next`: Çocuk node'lar

**Örnek AST Yapısı:**

```
Input: "int x = 5 + 3;"

AST:
NODE_PROGRAM
└─ NODE_STMT_LIST
   └─ NODE_VAR_DECL (type="int", name="x")
      └─ NODE_BIN_OP ("+")
         ├─ NODE_INT_LITERAL (5)
         └─ NODE_INT_LITERAL (3)
```

✅ **DOĞRU AST ÜRETİMİ:**

1. **Basit Expression:**
   ```minilang
   print(5 + 10);
   ```
   → NODE_PRINT → NODE_BIN_OP → iki NODE_INT_LITERAL

2. **Nested Expression:**
   ```minilang
   print((5 + 3) * 2);
   ```
   → NODE_PRINT → NODE_BIN_OP (*) → NODE_BIN_OP (+) → literaller

❌ **AST ÜRETİLEMEYEN DURUMLAR:**

1. **Syntax Hatası:**
   ```minilang
   int x = ;  // Parse başarısız, AST oluşturulmaz
   ```

2. **Eksik Token:**
   ```minilang
   print(5 +   // Expression tamamlanmamış
   ```
   → Parser hatası, AST oluşturulmaz

---

## 4. SEMANTIC ANALYSIS (ANLAM ÇÖZÜMLEMESİ)

### 4.1 Semantic Analysis Ne Yapar?

Semantic analysis, programın **anlamını** kontrol eder. Syntax doğru olsa bile, anlam hatası olabilir.

**Kontrol Ettiği Şeyler:**

1. **Tip Kontrolü (Type Checking):**
   - Değişken tipleri uyumlu mu?
   - Operatörler doğru tiplerle kullanılıyor mu?

2. **Değişken Çözümleme (Variable Resolution):**
   - Kullanılan değişken tanımlı mı?
   - Scope kuralları doğru mu?

3. **Hata Mesajları:**
   - Açık ve anlaşılır hata mesajları üretir

### 4.2 Scope (Kapsam) Yönetimi

**Scope Nedir?**
Scope, bir değişkenin geçerli olduğu bölgedir. İç içe scope'lar desteklenir.

**Scope Kuralları:**
- Yeni bir `{ }` bloğu yeni bir scope oluşturur
- İç scope, dış scope'taki değişkenleri görebilir
- Aynı scope'ta aynı isimde iki değişken tanımlanamaz

✅ **DOĞRU SEMANTIC INPUT:**

1. **Doğru Tip Ataması:**
   ```minilang
   int x = 5;        // int = int ✓
   float y = 3.14;   // float = float ✓
   ```

2. **Doğru Operatör Kullanımı:**
   ```minilang
   int a = 5 + 3;      // int + int = int ✓
   float b = 2.5 * 3;  // float * int = float ✓
   ```

3. **Scope Kuralları:**
   ```minilang
   int x = 5;
   {
       int y = 10;  // Yeni scope, yeni değişken
       x = x + y;   // Dış scope'taki x'e erişim ✓
   }
   ```

4. **Değişken Kullanımı:**
   ```minilang
   int x = 5;
   x = x + 10;  // x tanımlı, kullanılabilir ✓
   ```

❌ **HATALI SEMANTIC INPUT:**

1. **Tip Uyumsuzluğu:**
   ```minilang
   int x = "hello";  // HATA: int = string
   ```
   → Semantic error: "Type mismatch in initialization (x)"

2. **Tanımsız Değişken:**
   ```minilang
   x = 5;  // x tanımlı değil!
   ```
   → Semantic error: "Undeclared variable (x)"

3. **Tekrar Tanımlama:**
   ```minilang
   int x = 5;
   int x = 10;  // Aynı scope'ta tekrar tanım!
   ```
   → Semantic error: "Redeclaration of variable (x)"

4. **Yanlış Tip Ataması:**
   ```minilang
   int x = 5;
   x = "hello";  // int değişkenine string atanıyor
   ```
   → Semantic error: "Type mismatch in assignment (x)"

5. **String ile Aritmetik:**
   ```minilang
   string s = "hello";
   int x = s + 5;  // String ile aritmetik yapılamaz
   ```
   → Semantic error: "Binary operator requires numeric operands"

---

## 5. CODE GENERATION (KOD ÜRETİMİ)

### 5.1 Hedef Kod: Stack-Based Bytecode

Bu projede **Stack-Based Bytecode** formatı kullanılmıştır. Bu, bir Virtual Machine (VM) tarafından çalıştırılan düşük seviye bir kod formatıdır.

### 5.2 Bytecode Instruction Set (Komut Kümesi)

```c
BC_PUSH_INT    // Stack'e integer değer koy
BC_PUSH_FLOAT  // Stack'e float değer koy (henüz implement edilmemiş)
BC_LOAD        // Değişken değerini stack'e yükle (henüz implement edilmemiş)
BC_STORE       // Stack'ten değeri değişkene kaydet (henüz tam implement edilmemiş)
BC_ADD         // Stack'ten 2 değer al, topla, sonucu stack'e koy
BC_SUB         // Çıkarma
BC_MUL         // Çarpma
BC_DIV         // Bölme
BC_PRINT       // Stack'ten değer al ve yazdır
BC_HALT        // Program sonu
```

### 5.3 Code Generation Süreci

**Çalışma Mantığı:**

1. AST ağacını post-order (derinlik öncelikli) gezilir
2. Her node tipi için uygun bytecode instruction'ları üretilir
3. Instruction'lar bir array'de toplanır
4. Program sonunda BC_HALT eklenir

**Örnek Code Generation:**

```
Input: "print(5 + 10);"

AST:
NODE_PRINT
└─ NODE_BIN_OP ("+")
   ├─ NODE_INT_LITERAL (5)
   └─ NODE_INT_LITERAL (10)

Generated Bytecode:
1. BC_PUSH_INT 5    // 5'i stack'e koy
2. BC_PUSH_INT 10   // 10'u stack'e koy (stack: [5, 10])
3. BC_ADD           // Topla (stack: [15])
4. BC_PRINT         // 15'i yazdır (stack: [])
5. BC_HALT          // Bitir
```

### 5.4 Virtual Machine (VM) Çalıştırma

**VM Nasıl Çalışır?**

1. Stack tabanlı çalışır (Last-In-First-Out)
2. Her instruction sırayla çalıştırılır
3. Operatörler stack'ten operand'ları alır, sonucu stack'e koyar

**VM Execution Örneği:**

```c
Stack durumu:
[5]           <- BC_PUSH_INT 5
[5, 10]       <- BC_PUSH_INT 10
[15]          <- BC_ADD (5 + 10 = 15)
[]            <- BC_PRINT (15 yazdırıldı)
              <- BC_HALT (program bitti)
```

✅ **DOĞRU CODE GENERATION INPUT:**

1. **Basit Aritmetik:**
   ```minilang
   print(5 + 3);
   ```
   → Bytecode: PUSH 5, PUSH 3, ADD, PRINT, HALT

2. **Çoklu İşlemler:**
   ```minilang
   print((5 + 3) * 2);
   ```
   → Bytecode: PUSH 5, PUSH 3, ADD, PUSH 2, MUL, PRINT, HALT

3. **Negatif Sayı:**
   ```minilang
   print(-5);
   ```
   → Bytecode: PUSH 5, (UNARY_MINUS implement edilmeli), PRINT, HALT

❌ **CODE GENERATION BAŞARISIZ OLUR:**

1. **Semantic Hatası Varsa:**
   ```minilang
   int x = "hello";  // Semantic analiz başarısız
   ```
   → Code generation yapılmaz, program durur

2. **Parse Hatası Varsa:**
   ```minilang
   print(5 + ;  // Syntax hatası
   ```
   → AST oluşturulmaz, code generation yapılmaz

---

## 6. ÇALIŞAN ÖRNEK KOD

### 6.1 Basit Örnek

**test.minilang:**
```minilang
print(5 + 10);
```

**Çalıştırma:**
```bash
.\minilang.exe test.minilang
```

**Çıktı:**
```
MiniLang Compiler

=== AST ===
[NODE_PRINT]
  └─ [NODE_BIN_OP: +]
      ├─ [NODE_INT_LITERAL: 5]
      └─ [NODE_INT_LITERAL: 10]

=== Program Output ===
15
```

### 6.2 Daha Karmaşık Örnek

**example.minilang:**
```minilang
int x = 5;
int y = 10;
print(x + y);
```

**Not:** Bu örnek için değişken yönetimi (LOAD/STORE) tam implement edilmiş olmalı. Şu anki implementasyonumuzda basit expression'lar çalışır.

---

## 7. ÖZET: COMPILER PIPELINE

```
Kaynak Kod (test.minilang)
    ↓
[1. LEXER] → Token'lar (INT, PLUS, ID, vs.)
    ↓
[2. PARSER] → AST (Abstract Syntax Tree)
    ↓
[3. SEMANTIC ANALYSIS] → Tip kontrolü, scope kontrolü
    ↓
[4. CODE GENERATION] → Bytecode instructions
    ↓
[5. VM EXECUTION] → Program çıktısı
```

Her aşamada hata varsa, sonraki aşamaya geçilmez ve uygun hata mesajı verilir.

---

## 8. SINIRLAMALAR VE GELECEKTEKİ GELIŞTIRMELER

**Mevcut Sınırlamalar:**

1. Değişken yönetimi (LOAD/STORE) tam implement edilmemiş
2. String işlemleri sınırlı
3. Float operasyonları VM'de tam desteklenmiyor
4. Fonksiyon tanımlama yok
5. Return statement implement edilmemiş

**Geliştirilebilir:**

1. Tam değişken yönetimi (stack frame'ler)
2. String concatenation
3. Daha fazla operatör
4. Fonksiyon desteği
5. Hata mesajlarında satır numarası gösterimi

