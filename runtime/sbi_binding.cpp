#include <runtime/sbi_binding.hpp>

namespace sbi {

result_t get_spec_version() {
    return detail::ecall_with_0_args(0, 0x10);
}

result_t get_impl_id() {
    return detail::ecall_with_0_args(1, 0x10);
}

result_t get_impl_version() {
    return detail::ecall_with_0_args(2, 0x10);
}

result_t probe_extension(long extension) {
    return detail::ecall_with_1_args(extension, 3, 0x10);
}

result_t send_ipi(unsigned long hart_mask, unsigned long hart_mask_base) {
    return detail::ecall_with_2_args(hart_mask, hart_mask_base, 0, 0x735049);
}

result_t console_write(unsigned long size, unsigned long base_address_lo, unsigned long base_address_hi) {
    return detail::ecall_with_3_args(size, base_address_lo, base_address_hi, 0, 0x4442434E);
}
result_t console_read(unsigned long size, unsigned long base_address_lo, unsigned long base_address_hi) {
    return detail::ecall_with_3_args(size, base_address_lo, base_address_hi, 1, 0x4442434E);
}

} // namespace sbi