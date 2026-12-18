## Сборка

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
./build/DES_tests
./build/DES_lab
```

## Примеры запуска из корня лабораторной 

```bash
./build/DES_lab DES enc CBC PKCS7 133457799bbcdff1 IMG_4088.JPG image.bin 1234567890abcdef
./build/DES_lab DES dec CBC PKCS7 133457799bbcdff1 image.bin restored-des.JPG 1234567890abcdef
./build/DES_lab DEAL enc CBC PKCS7 00112233445566778899aabbccddeeff IMG_4088.JPG image.bin 1234567890abcdef1234567890abcdef
./build/DES_lab DEAL dec CBC PKCS7 00112233445566778899aabbccddeeff image.bin restored-deal.JPG 1234567890abcdef1234567890abcdef
./build/DES_lab TripleDES enc CBC PKCS7 0123456789abcdeffedcba987654321089abcdef01234567 IMG_4088.JPG image.3des 1234567890abcdef
./build/DES_lab TripleDES dec CBC PKCS7 0123456789abcdeffedcba987654321089abcdef01234567 image.3des restored-3des.JPG 1234567890abcdef
cmp IMG_4088.JPG restored-3des.JPG
cmp IMG_4088.JPG restored-des.JPG
cmp IMG_4088.JPG restored-deal.JPG
```