#include "totp.hpp"
#include <vector>
#include <stdexcept>
#include <ctime>
#include <random>
#include <sstream>
#include <iomanip>
#include <QtCore/QByteArray>
#include <QtCore/QCryptographicHash>
#include <QtCore/QMessageAuthenticationCode>
#include <cstdint>

// ---------- Base32 (RFC 4648) ----------
static std::vector<uint8_t> base32_decode(const std::string& s) {
    int8_t map[256]; std::fill(std::begin(map), std::end(map), -1);
    const char* alpha = "ABCDEFGHIJKLMNOPQRSTUVWXYZ234567";
    for (int i = 0; i < 32; ++i) map[(unsigned char)alpha[i]] = i;
    for (int c='a'; c<='z'; ++c) map[(unsigned char)c] = map[(unsigned char)(c-32)];

    int buffer = 0, bits = 0; std::vector<uint8_t> out;
    for (unsigned char c : s) {
        if (c=='='||c==' '||c=='\t'||c=='\n'||c=='\r') continue;
        int v = map[c]; if (v < 0) throw std::runtime_error("Invalid Base32");
        buffer = (buffer<<5) | v; bits += 5;
        if (bits >= 8) { out.push_back(uint8_t((buffer>>(bits-8))&0xFF)); bits -= 8; }
    }
    return out;
}

static std::string base32_encode(const std::vector<uint8_t>& data) {
    const char* alpha = "ABCDEFGHIJKLMNOPQRSTUVWXYZ234567";
    std::string out; int buffer=0, bits=0;
    for (uint8_t b : data) {
        buffer = (buffer<<8)|b; bits+=8;
        while (bits>=5) { out.push_back(alpha[(buffer>>(bits-5))&31]); bits-=5; }
    }
    if (bits>0) out.push_back(alpha[(buffer<<(5-bits))&31]);
    return out;
}

// ---------- secret ----------
std::string totp_generate_base32_secret(int bytes) {
    std::random_device rd; std::mt19937_64 gen(rd());
    std::uniform_int_distribution<int> dist(0,255);
    std::vector<uint8_t> raw(bytes);
    for (int i=0;i<bytes;++i) raw[i]=uint8_t(dist(gen));
    return base32_encode(raw);
}

// ---------- HOTP/TOTP ----------
static uint32_t hotp(const std::vector<uint8_t>& key, uint64_t counter, int digits=6) {
    unsigned char msg[8];
    for (int i = 7; i >= 0; --i) {
        msg[i] = static_cast<unsigned char>(counter & 0xFF);
        counter >>= 8;
    }

    QByteArray mac = QMessageAuthenticationCode::hash(
        QByteArray(reinterpret_cast<const char*>(msg), 8),
        QByteArray(reinterpret_cast<const char*>(key.data()), int(key.size())),
        QCryptographicHash::Sha1);

    const unsigned char* h = reinterpret_cast<const unsigned char*>(mac.constData());
    int off = h[19] & 0x0F;
    uint32_t bin = ((h[off] & 0x7F) << 24) | (h[off+1] << 16) | (h[off+2] << 8) | h[off+3];

    uint32_t mod = 1; for (int i=0;i<digits;++i) mod*=10;
    return bin % mod;
}

static std::string pad6(uint32_t v) {
    std::ostringstream oss; oss<<std::setw(6)<<std::setfill('0')<<v; return oss.str();
}

static uint64_t step_now(int stepSeconds){ return uint64_t(std::time(nullptr))/uint64_t(stepSeconds); }

bool totp_verify_now(const std::string& base32Secret,
                     const std::string& code6,
                     int stepSeconds,
                     int window)
{
    std::vector<uint8_t> key = base32_decode(base32Secret);
    uint64_t t = step_now(stepSeconds);
    for (int w=-window; w<=window; ++w) {
        if (pad6(hotp(key, t + w)) == code6) return true;
    }
    return false;
}

std::string totp_current_code(const std::string& base32Secret, int stepSeconds) {
    std::vector<uint8_t> key = base32_decode(base32Secret);
    return pad6(hotp(key, step_now(stepSeconds)));
}
