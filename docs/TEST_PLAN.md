# Verification plan

Do not attach propellers during development or bench testing.

1. **CAD review:** confirm dimensions against datasheets; inspect clearances, fastener access, mass and center of gravity.
2. **PCB review:** component-by-component schematic review; ERC; hand-routed PCB; DRC; power and thermal calculations; independent review.
3. **Power-on:** current-limited bench supply, no motors connected; verify rails, ripple, reset and brownout behaviour.
4. **Firmware unit tests:** sensor conversion, filtering, PID math, receiver timeout and state transitions using recorded/synthetic data.
5. **SITL:** simulate attitude disturbances, sensor noise, RC loss, GNSS loss, low battery and invalid home position.
6. **Camera:** verify preview latency, recording start/stop, file integrity, storage exhaustion and thermal behaviour.
7. **Ground tests:** only after independent review; remove propellers; verify motor direction and failsafe with suitable safe fixtures.
8. **Flight testing:** only after the design is reviewed, legal requirements are checked, and a competent pilot conducts a controlled test in a safe permitted area.

Record test date, hardware revision, firmware commit, setup, measured results, failures and corrective actions. Never claim a test passed unless it was actually performed.
