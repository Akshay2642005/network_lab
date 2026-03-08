set ns [new Simulator]

set tf [open linkstate.tr w]
set nf [open linkstate.nam w]

$ns trace-all $tf
$ns namtrace-all $nf

proc finish {} {
  global ns tf nf
  $ns flush-trace
  close $tf
  close $nf
  exit 0
}

set n0 [$ns node]
set n1 [$ns node]
set n2 [$ns node]
set n3 [$ns node]

$ns duplex-link $n0 $n1 10Mb 10ms DropTail
$ns duplex-link $n1 $n3 10Mb 10ms DropTail
$ns duplex-link $n0 $n2 10Mb 10ms DropTail
$ns duplex-link $n2 $n3 10Mb 10ms DropTail


$ns rtproto LS

set udp [new Agent/UDP]
$ns attach-agent $n0 $udp

set null [new Agent/Null]
$ns attach-agent $n3 $null

$ns connect $udp $null

set cbr [new Application/Traffic/CBR]
$cbr attach-agent $udp
$cbr set rate_ 1Mb

$ns at 0.5 "$cbr start"
$ns rtmodel-at 1.0 down $n9 $n1
$ns at 2.0 "finish"
$ns run
