"""VM CPU admission now runs in drive.py on the coordinator."""

if __name__ == "__main__":
    raise SystemExit(
        "VM CPU scaling is built into drive.py. Use cpu-low, cpu-high and ramp-step in control.json."
    )
