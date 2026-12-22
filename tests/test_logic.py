"""Software control-logic tests for 2WD-Competition-Robot-Car."""
import unittest


def clamp(v, lo, hi):
    return max(lo, min(hi, v))


def proportional_line_steer(ir_l, ir_c, ir_r, base=55.0, kp=26.0, cap=90.0):
    cnt = int(ir_l) + int(ir_c) + int(ir_r)
    if cnt == 0:
        return 0.0, 0.0
    err = (int(ir_r) - int(ir_l)) / float(cnt)
    corr = err * kp
    return clamp(base + corr, -cap, cap), clamp(base - corr, -cap, cap)


def battery_state(adc_raw_12bit, ref_v=3.30, ratio=4.03, warn_v=6.80, cutoff_v=6.20):
    vbat = (adc_raw_12bit / 4095.0) * ref_v * ratio
    if vbat < cutoff_v:
        return vbat, "CUTOFF"
    if vbat < warn_v:
        return vbat, "WARN"
    return vbat, "OK"


class RingLog:
    def __init__(self, cap=4):
        self.cap = cap
        self.buf = []

    def log(self, tag, detail):
        self.buf.append((tag, detail))
        if len(self.buf) > self.cap:
            self.buf.pop(0)


class TestCompetitionLogic(unittest.TestCase):
    def test_proportional_line_follow(self):
        self.assertEqual(proportional_line_steer(False, True, False), (55.0, 55.0))
        l, r = proportional_line_steer(False, False, True)  # Line right -> steer right (L>R)
        self.assertGreater(l, r)
        l, r = proportional_line_steer(True, False, False)  # Line left -> steer left (R>L)
        self.assertGreater(r, l)
        self.assertEqual(proportional_line_steer(False, False, False), (0.0, 0.0))

    def test_battery_thresholds(self):
        _, s_ok = battery_state(2400)   # ~7.79 V
        _, s_warn = battery_state(2000) # ~6.49 V
        _, s_cut = battery_state(1800)  # ~5.84 V
        self.assertEqual(s_ok, "OK")
        self.assertEqual(s_warn, "WARN")
        self.assertEqual(s_cut, "CUTOFF")

    def test_ring_logger_capacity(self):
        rl = RingLog(cap=3)
        for i in range(5):
            rl.log("EVT", f"#{i}")
        self.assertEqual([d for _, d in rl.buf], ["#2", "#3", "#4"])

    def test_practice_vs_comp_speed_cap(self):
        self.assertEqual(clamp(80, 15, 55), 55)  # Practice cap
        self.assertEqual(clamp(80, 15, 90), 80)  # Comp cap


if __name__ == "__main__":
    unittest.main(verbosity=2)
