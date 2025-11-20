#pragma once
#include <string>

// Make a new random Base32 secret (20 bytes -> ~32 Base32 chars)
std::string totp_generate_base32_secret(int bytes = 20);

// Verify a 6-digit code for the current time
bool totp_verify_now(const std::string& base32Secret,
                     const std::string& code6,
                     int stepSeconds = 30,
                     int window = 1);

// Get the current 6-digit code (useful for testing)
std::string totp_current_code(const std::string& base32Secret,
                              int stepSeconds = 30);
