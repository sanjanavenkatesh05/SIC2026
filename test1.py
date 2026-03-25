import tm1637
d=tm1637.TM1637(clk=4,dio=5)
d.brightness(7)
d.write([127,127,127,127])