.PHONY: clean

%.bit: src/%.sv
	yosys -p "synth_ecp5 -top top -json build/$*.json" $^
	nextpnr-ecp5 --25k --package CABGA256 --speed 6 --json build/$*.json --textcfg build/$*.cfg --lpf $*.lpf --freq 12
	ecppack --svf build/$*.svf build/$*.cfg $@

clean:
	rm -f build/*
