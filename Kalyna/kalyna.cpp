#include <iostream>
#include <cryptopp/kalyna.h>
#include <cryptopp/hex.h> //отображение байтов шестнадцатеричными символами
#include <cryptopp/files.h>

int main()
{
    using namespace CryptoPP;

    byte key[16] = {
        0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07,
        0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F
    };

    byte pt[16] = {
        0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17,
        0x18, 0x19, 0x1A, 0x1B, 0x1C, 0x1D, 0x1E, 0x1F
    };

    byte ct[16];
    byte dec[16];

    Kalyna128::Encryption ctx; //объект для шифр.

    //Подготовка раундовых ключей
            //массив с ключем, размер(байті)
    ctx.SetKey(key, 16); 
    //шифруем (откуда читаем, куда пишем)
    ctx.ProcessBlock(pt, ct); //прочитай 16 байт из pt и зашифр и запиши результат в ct

    //разшифр
    Kalyna128::Decryption ctx_dec;
    ctx_dec.SetKey(key, 16);
    ctx_dec.ProcessBlock(ct, dec);

    std::string ciphertext;
    std::string decrypted;
//превращаем в читаемый текст(п.ч было в байтах)

std::cout << "ciphertext: " << std::endl;
StringSource(ct, 16, true,
    new HexEncoder(new FileSink(std::cout)));

std::cout << "decrypted : " << std::endl;
StringSource(dec, 16, true,
    new HexEncoder(new FileSink(std::cout)));

std::cout << '\n';

}