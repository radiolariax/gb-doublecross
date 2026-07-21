#include <cstdint>

// forward declaration of FlagsRegister class

class FlagsRegister {
    private:
        bool zero = false;
        bool subtract = false;
        bool half_carry = false;
        bool carry = false;

        static constexpr uint8_t ZERO_FLAG_BYTE_POSITION = 7;
        static constexpr uint8_t SUBTRACT_FLAG_BYTE_POSITION = 6;
        static constexpr uint8_t HALF_CARRY_FLAG_BYTE_POSITION = 5;
        static constexpr uint8_t CARRY_FLAG_BYTE_POSITION = 4;

    public:

        // inits
        FlagsRegister() = default;
        FlagsRegister(bool z, bool s, bool hc, bool c) : zero(z), subtract(s), half_carry(hc), carry(c) {}

        // getters and setters
        bool get_zero() const { return zero; }
        void set_zero(bool val) { zero = val; }

        bool get_subtract() const { return subtract; }
        void set_subtract(bool val) { subtract = val; }

        bool get_half_carry() const { return half_carry; }
        void set_half_carry(bool val) { half_carry = val; }

        bool get_carry() const { return carry; }
        void set_carry(bool val) { carry = val; }

        uint8_t to_u8() const {
            return (static_cast<uint8_t>(zero) << ZERO_FLAG_BYTE_POSITION) |
                (static_cast<uint8_t>(subtract) << SUBTRACT_FLAG_BYTE_POSITION) |
                (static_cast<uint8_t>(half_carry) << HALF_CARRY_FLAG_BYTE_POSITION) |
                (static_cast<uint8_t>(carry) << CARRY_FLAG_BYTE_POSITION);
        }

        static FlagsRegister from_u8(uint8_t byte) {
            bool z = ((byte >> ZERO_FLAG_BYTE_POSITION) & 0b1) != 0;
            bool s = ((byte >> SUBTRACT_FLAG_BYTE_POSITION) & 0b1) != 0;
            bool hc = ((byte >> HALF_CARRY_FLAG_BYTE_POSITION) & 0b1) != 0;
            bool c = ((byte >> CARRY_FLAG_BYTE_POSITION) & 0b1) != 0;
            return FlagsRegister(z, s, hc, c);
        }
};

class GBRegisters {
private:
    uint8_t A_REG_Acc_8b = 0x00;
    FlagsRegister F_REG_Flg_8b;

    uint8_t B_REG_Gen_8b = 0x00;
    uint8_t C_REG_Gen_8b = 0x00;

    uint8_t D_REG_Gen_8b = 0x00;
    uint8_t E_REG_Gen_8b = 0x00;

    uint8_t H_REG_Gen_8b = 0x00;
    uint8_t L_REG_Gen_8b = 0x00;

public:
    // Constructor matching pub fn new() -> Self
    GBRegisters() : F_REG_Flg_8b(false, false, false, false) {}

    // Getters and Setters for 8-bit registers (needed since fields are private)
    uint8_t get_a() const { return A_REG_Acc_8b; }
    void set_a(uint8_t val) { A_REG_Acc_8b = val; }

    const FlagsRegister& get_f() const { return F_REG_Flg_8b; }
    void set_f(const FlagsRegister& val) { F_REG_Flg_8b = val; }

    // BC 2-byte register pair
    uint16_t get_bc_reg() const {
        uint16_t b_reg_as_u16 = static_cast<uint16_t>(B_REG_Gen_8b);
        uint16_t c_reg_as_u16 = static_cast<uint16_t>(C_REG_Gen_8b);
        return (b_reg_as_u16 << 8) | c_reg_as_u16;
    }

    void set_bc_reg(uint16_t value) {
        B_REG_Gen_8b = static_cast<uint8_t>(value >> 8);
        C_REG_Gen_8b = static_cast<uint8_t>(value & 0x00FF);
    }

    // DE 2-byte register pair
    uint16_t get_de_reg() const {
        uint16_t d_reg_as_u16 = static_cast<uint16_t>(D_REG_Gen_8b);
        uint16_t e_reg_as_u16 = static_cast<uint16_t>(E_REG_Gen_8b);
        return (d_reg_as_u16 << 8) | e_reg_as_u16;
    }

    void set_de_reg(uint16_t value) {
        D_REG_Gen_8b = static_cast<uint8_t>(value >> 8);
        E_REG_Gen_8b = static_cast<uint8_t>(value & 0x00FF);
    }

    // HL 2-byte register pair
    uint16_t get_hl_reg() const {
        uint16_t h_reg_as_u16 = static_cast<uint16_t>(H_REG_Gen_8b);
        uint16_t l_reg_as_u16 = static_cast<uint16_t>(L_REG_Gen_8b);
        return (h_reg_as_u16 << 8) | l_reg_as_u16;
    }

    void set_hl_reg(uint16_t value) {
        H_REG_Gen_8b = static_cast<uint8_t>(value >> 8);
        L_REG_Gen_8b = static_cast<uint8_t>(value & 0x00FF); // Fixed bug: was E_REG_Gen_8b in your Rust copy!
    }

    // AF 2-byte register pair
    uint16_t get_af_reg() const {
        uint16_t a_reg_as_u16 = static_cast<uint16_t>(A_REG_Acc_8b);
        uint16_t f_reg_as_u16 = static_cast<uint16_t>(F_REG_Flg_8b.to_u8());
        return (a_reg_as_u16 << 8) | f_reg_as_u16;
    }

    void set_af_reg(uint16_t value) {
        A_REG_Acc_8b = static_cast<uint8_t>(value >> 8);
        F_REG_Flg_8b = FlagsRegister::from_u8(static_cast<uint8_t>(value & 0x00FF));
    }
};