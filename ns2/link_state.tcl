set ns [new Simulator]

set tf [open out.tr w]
set nf [open out.nam w]

$ns trace-all $tf
$ns namtrace-all $nf

proc finish {} {
  global ns tf nf
  flush-trace $ns
  close $tf
  close $nf
  exit 0
}

set n0 [$ns node]
set n1 [$ns node]
set n2 [$ns node]
set n3 [$ns node]
set n4 [$ns node]

$ns duplex-link $n0 $n1 10Mb 10ms DropTail
$ns duplex-link $n1 $n3 10Mb 10ms DropTail
$ns duplex-link $n0 $n2 10Mb 10ms DropTail
$ns duplex-link $n2 $n3 10Mb 10ms DropTail
$ns duplex-link $n3 $n4 10Mb 10ms DropTail
$ns duplex-link $n1 $n4 10Mb 10ms DropTail


$ns rtproto LS


set udp [new Agent/UDP]
$ns attach-agent $n0 $UDP

set null [new Agent/Null]
$ns attach-agent $n4 $null

$ns connect $udp $null


set cbr [new Application/Traffic/CBR]
$cbr set rate_ 1Mb
$cbr attach-agent $udp


$ns at 0.5 "$cbr start"
$ns rtmodel-at 1.0 down $n0, $n4
$ns at 1.5 "$cbr stop"
$ns at 2.0 "finish"
$ns run
