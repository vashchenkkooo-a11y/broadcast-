#include "kalyna_cipher.hpp"
//crc алгоритм проверки целостности пакета
//занести под класс кей и iv и чтобы они не статик были? типо такого и понять почему
//враппер для калины
//ctr гамування
//потоковый сделать шифр, щас он блочный 
using namespace CryptoPP;


static const BlockPaddingSchemeDef::BlockPaddingScheme padding =
    BlockPaddingSchemeDef::PKCS_PADDING;

std::string Kalyna::kalyna_encrypt(const std::string &plaintext)
{
    std::string ciphertext;

    // Шифр
    CBC_Mode<Kalyna128>::Encryption ctx;
    ctx.SetKeyWithIV(key_, 16, iv_, 16);

    StreamTransformationFilter encryptor(
        ctx, new StringSink(ciphertext), padding);

    encryptor.Put(reinterpret_cast<const byte *>(plaintext.data()), plaintext.size());
    encryptor.MessageEnd();

    return ciphertext;
}

std::string Kalyna::kalyna_decrypt(const std::string &ciphertext)
{
    std::string decrypted;

    //расшифр
    CBC_Mode<Kalyna128>::Decryption ctx_dec;
    ctx_dec.SetKeyWithIV(key_, 16, iv_, 16);

    StringSource(ciphertext, true,
                 new StreamTransformationFilter(
                     ctx_dec, new StringSink(decrypted), padding));

    return decrypted;
}